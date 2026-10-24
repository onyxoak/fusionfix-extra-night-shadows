// OnyxOak modification project: Extra Night Shadows Fix and Better Headlights.
// Project direction, integration and visual testing by OnyxOak; Codex-assisted development.
// Modification notice: 2026-09-27. See ATTRIBUTION.md for upstream credits and GPL-3.0.
// Official release: https://www.nexusmods.com/gta4/mods/1459

#pragma once

#include "PlayerShadowBudget.hpp"
#include "NativeLampSelection35.hpp"
#include <cstring>

// Offline-testable transaction around the seven-slot policy. This owns copied
// candidate records, never game pointers across passes. A failed check leaves
// every original output byte unchanged and discards provisional policy history.
namespace fusionfix::shadows::budget
{
    class ShadowAllocationPass
    {
    public:
        static constexpr std::size_t LightBytes = 0x80;
        static constexpr std::size_t Capacity = PlayerShadowBudget::InputCapacity;

        void Begin(Frame frame, const void* list, std::uint32_t count, bool nativeIdentityIsolation = false) noexcept
        {
            active_ = true;
            committedGeneration320_ = 0;
            if (!++invocationGeneration320_) ++invocationGeneration320_;
            inputFrame320_ = frame.serial;
            nativeIdentityIsolation_ = nativeIdentityIsolation;
            const auto address = reinterpret_cast<std::uintptr_t>(list);
            failed_ = !list || count > 4096 ||
                (count <= 4096 && address > UINTPTR_MAX - static_cast<std::uintptr_t>(count) * LightBytes);
            failureCode_ = failed_ ? 1 : 0;
            count_ = 0;
            indexRecords_.fill(0);
            keyRecords_.fill(0);
            list_ = list;
            listCount_ = count;
            policy_.BeginPass(frame);
        }

        void Cancel() noexcept
        {
            committedGeneration320_ = 0;
            active_ = false;
            failed_ = true;
            policy_.Reset();
        }

        // Native quality/update-divisor gates can return without reaching the
        // output boundary. Retain history, but never reuse this pass's inputs.
        void EndInvocation() noexcept
        {
            committedGeneration320_ = 0;
            if (failed_) policy_.Reset();
            active_ = false;
        }

        // The adapter calls this ONLY at the native engine-eligible boundary.
        // Eligibility/volume policy can reject a light without invalidating the
        // pass, but ownership collisions, overflow, and invalid copies cannot.
        void Observe(Candidate candidate, const void* currentLight) noexcept
        {
            if (!active_ || failed_) return;
            if (!currentLight || candidate.index >= listCount_ || !candidate.key || !candidate.engineEligible ||
                !std::isfinite(candidate.distanceSquared) || candidate.distanceSquared < 0 ||
                count_ == Capacity ||
                currentLight != static_cast<const std::uint8_t*>(list_) + candidate.index * LightBytes)
            {
                failureCode_ = count_ == Capacity ? 4 : 2;
                failed_ = true;
                return;
            }
            if (indexRecords_[candidate.index])
            {
                failureCode_ = 3;
                failed_ = true;
                return;
            }
            // Exact-key comparison with bounded linear probing. Hash collisions
            // do not imply duplicate ownership. Load is at most640/2048.
            std::size_t cell = KeyCell(candidate.key);
            while (keyRecords_[cell])
            {
                if (records_[keyRecords_[cell] - 1].candidate.key == candidate.key)
                {
                    // Native-selected membership can contain opaque key aliases.
                    // Preserve every index/snapshot; isolated native mode never
                    // uses these aliases as policy identity or manufactures keys.
                    if(nativeIdentityIsolation_) break;
                    failureCode_ = 3;
                    failed_ = true;
                    return;
                }
                cell = (cell + 1) & (KeyCells - 1);
            }
            auto& record = records_[count_++];
            record.candidate = candidate;
            indexRecords_[candidate.index] = static_cast<std::uint16_t>(count_);
            keyRecords_[cell] = static_cast<std::uint16_t>(count_);
            std::memcpy(record.snapshot.data(), currentLight, LightBytes);
            if(!nativeIdentityIsolation_) policy_.AddUnique(candidate);
        }

        // This is the sole engine write: exactly seven int32 indices, after all
        // input records and the native output layout have passed validation.
        bool Commit(const void* list, std::uint32_t count, std::int32_t* sevenIndices, bool preserveNativeLamps = false,
                    bool preserveNativeSelection = false) noexcept
        {
            if (!active_ || failed_ || !sevenIndices || list != list_ || count != listCount_)
                return Abort();
            for (std::size_t i = 0; i < count_; ++i)
                if (std::memcmp(records_[i].snapshot.data(),
                        static_cast<const std::uint8_t*>(list) + records_[i].candidate.index * LightBytes,
                        LightBytes) != 0)
                    return Abort(6);
            for (std::size_t i = 0; i < PlayerShadowBudget::SlotCount; ++i)
            {
                const auto index = sevenIndices[i];
                if (index < -1 || (index >= 0 && !Find(static_cast<std::uint32_t>(index))))
                    return Abort();
                for (std::size_t j = 0; index >= 0 && j < i; ++j)
                    if (sevenIndices[j] == index) return Abort();
            }

            // Native continuity already ranked these winners. Running the
            // independent seven-slot policy here would compute a discarded
            // selection. Snapshot, membership and duplicate guards still run.
            const bool nativeSelectionOnly = preserveNativeLamps && preserveNativeSelection;
            if(nativeIdentityIsolation_ && !nativeSelectionOnly) return Abort();
            if (nativeSelectionOnly && !nativeIdentityIsolation_ && !policy_.UniqueInputSafe()) return Abort();
            auto selected = nativeSelectionOnly ? PlayerShadowBudget::Selection{} : policy_.Finalize();
            if (preserveNativeLamps) {
                PlayerShadowBudget::Selection native{}; native.safeToApply = true;
                for (unsigned i=0;i<7;++i) if (sevenIndices[i]>=0) {
                    const auto& c=Find(static_cast<std::uint32_t>(sevenIndices[i]))->candidate;
                    native.slots[i]={c.key,c.generation,c.index,c.kind};
                    native.validMask|=static_cast<std::uint8_t>(1u<<i); ++native.count;
                }
                // When continuity was applied inside native sorting, a second
                // headlight rerank here would undo that same frame's decision.
                selected=preserveNativeSelection ? native : PreserveNativeLampSlots(native,selected);
            }
            if (!selected.safeToApply || selected.inputOverflow || selected.ambiguousRecords || (selected.validMask & 0x80))
                return Abort();
            std::array<std::int32_t, PlayerShadowBudget::SlotCount> output{};
            output.fill(-1);
            std::size_t outputCount = 0;
            for (std::size_t i = 0; i < output.size(); ++i)
            {
                if (!(selected.validMask & (1u << i))) continue;
                const auto& slot = selected.slots[i];
                const auto* current = Find(slot.index);
                if (!current || slot.index >= count || slot.key != current->candidate.key ||
                    slot.generation != current->candidate.generation || slot.kind != current->candidate.kind)
                    return Abort();
                for (std::size_t j = 0; j < i; ++j)
                    if (output[j] == static_cast<std::int32_t>(slot.index)) return Abort();
                output[i] = static_cast<std::int32_t>(slot.index);
                ++outputCount;
            }
            if (outputCount != selected.count) return Abort();
            std::memcpy(sevenIndices, output.data(), sizeof(output));
            publishedSelection_ = selected;
            committedGeneration320_ = invocationGeneration320_;
            if (nativeSelectionOnly) policy_.Reset();
            active_ = false;
            return true;
        }

        // Post-commit consumers need a completed transaction, not collection's
        // Active(). The receipt lives only until this invocation ends/cancels or
        // another Begin replaces its exact frame/list/count input identity.
        std::uint64_t CommittedSelectionFor320(const void* list,std::uint32_t count,
                                             std::uint64_t frameSerial) const noexcept {
            return !active_ && !failed_ && committedGeneration320_ == invocationGeneration320_ &&
                frameSerial == inputFrame320_ && list == list_ && count == listCount_
                ? committedGeneration320_ : 0;
        }
        const PlayerShadowBudget::Selection& LastSelection() const noexcept { return publishedSelection_; }
        bool WasObserved(std::uint64_t key,std::uint64_t generation) const noexcept {
            for(std::size_t i=0;i<count_;++i)
                if(records_[i].candidate.key==key && records_[i].candidate.generation==generation) return true;
            return false;
        }
        unsigned FailureCode() const noexcept { return failureCode_; }
        bool Active() const noexcept { return active_ && !failed_; }
        bool InputsUnchanged(const void* list,std::uint32_t count) const noexcept {
            if(!Active() || list!=list_ || count!=listCount_)return false;
            for(std::size_t i=0;i<count_;++i)
                if(std::memcmp(records_[i].snapshot.data(),
                    static_cast<const std::uint8_t*>(list)+records_[i].candidate.index*LightBytes,
                    LightBytes))return false;
            return true;
        }

    private:
        struct Record
        {
            Candidate candidate{};
            std::array<std::uint8_t, LightBytes> snapshot{};
        };
        const Record* Find(std::uint32_t index) const noexcept
        {
            if (index >= indexRecords_.size() || !indexRecords_[index]) return nullptr;
            return &records_[indexRecords_[index] - 1];
        }
        static constexpr std::size_t KeyCells = 2048;
        static std::size_t KeyCell(std::uint64_t key) noexcept
        {
            key ^= key >> 33;
            key *= UINT64_C(0xff51afd7ed558ccd);
            key ^= key >> 33;
            return static_cast<std::size_t>(key) & (KeyCells - 1);
        }
        bool Abort(unsigned reason = 5) noexcept { failureCode_ = reason; Cancel(); return false; }
        PlayerShadowBudget policy_{};
        PlayerShadowBudget::Selection publishedSelection_{};
        std::array<Record, Capacity> records_{};
        // One-based record positions; zero denotes an empty current-pass cell.
        std::array<std::uint16_t, 4096> indexRecords_{};
        std::array<std::uint16_t, KeyCells> keyRecords_{};
        std::size_t count_{};
        const void* list_{};
        std::uint32_t listCount_{};
        std::uint64_t invocationGeneration320_{},committedGeneration320_{},inputFrame320_{};
        bool active_{};
        bool nativeIdentityIsolation_{};
        bool failed_{};
        unsigned failureCode_{};
    };
}

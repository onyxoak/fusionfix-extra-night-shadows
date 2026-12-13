#include <cassert>
#include <cstdint>
uintptr_t ff=0x10000000;
bool modernBackend402=true;
namespace pe {uintptr_t mapped=ff;void* ModuleAt(uintptr_t){return reinterpret_cast<void*>(mapped);}}
namespace ModernBackend402 {
struct Image {uintptr_t mappedBase=ff;}fixture;
Image* image=&fixture;void* pinned=reinterpret_cast<void*>(ff);bool managerContract403=true;
}
namespace FusionBackend130 {
bool prepared=false;void* pinnedModule{};
struct Lease {bool owned=false;bool Owns()const{return owned;}}lease;
}
#include "pole-backend428-extracted.inc"
int main(){
 assert(BackendOwned428(false)&&BackendOwned428(true));
 ModernBackend402::managerContract403=false;assert(BackendOwned428(false)&&!BackendOwned428(true));ModernBackend402::managerContract403=true;
 ModernBackend402::image=nullptr;assert(!BackendOwned428(false));ModernBackend402::image=&ModernBackend402::fixture;
 ++ModernBackend402::fixture.mappedBase;assert(!BackendOwned428(true));--ModernBackend402::fixture.mappedBase;
 ModernBackend402::pinned=reinterpret_cast<void*>(ff+1);assert(!BackendOwned428(false));ModernBackend402::pinned=reinterpret_cast<void*>(ff);
 ++pe::mapped;assert(!BackendOwned428(false));--pe::mapped;
 modernBackend402=false;assert(!BackendOwned428(false));
 FusionBackend130::prepared=true;FusionBackend130::pinnedModule=reinterpret_cast<void*>(ff);FusionBackend130::lease.owned=true;
 assert(BackendOwned428(false)&&BackendOwned428(true));
 FusionBackend130::lease.owned=false;assert(!BackendOwned428(true));
}

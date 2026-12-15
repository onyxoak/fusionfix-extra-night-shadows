#pragma once
#define BOX216_SHADER_HASH "6f17f3f64a20d534d646c8c531198fbd3e019166b41aa6ce4729b4318e429ebb"


inline constexpr char BOX227_SHADER_HASH[]="86db809154f3b1249bb4bb6ea3adaa388ff40ae5c91bb232cedc215eb09e1ba4";

#include <string_view>
#include "ProxyShader278Identity.hpp"
namespace box_shader216 {
inline bool CompleteModernReceiver(std::string_view hash) noexcept {
 return hash=="0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da"||
        hash=="ea93608bf95dab58b2324eca8fe831a16e75c2434d7b1887d03a1a3fca92c315"||
        hash=="b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da";
}
inline unsigned ModernInstructionSlots418(std::string_view hash) noexcept {
 if(hash=="4cf3b763c727200366576d86ca3f48ef4c0aaaf898c0149836af5ba40888918a")return 560;
 if(hash=="0a6c6ad04c9e9f894226dd4cd71eaccac2fdbf856f9e5c9864ce27f15dc588da")return 561;
 // All eleven paired programs retain their bindings and upstream techniques.
 // The contact receiver adds three instructions to the pedestrian leaf.
 if(hash=="ea93608bf95dab58b2324eca8fe831a16e75c2434d7b1887d03a1a3fca92c315")return 564;
 if(hash=="b2a3b1cc883e3c9f38f0a800fa7731adecdedf96196f1774200c8e33a3ed74da")return 597;
 return 0;
}
inline bool Modern402(std::string_view hash) noexcept {return ModernInstructionSlots418(hash)!=0;}
inline bool SupportsProxy(std::string_view hash) noexcept {return hash==PROXY278_SHADER_HASH||hash=="acb300b0d83c34731101ef882a73520ec0604997612b1b34517fad8b8c1e45f7"||Modern402(hash);}
inline bool SupportsFallback(std::string_view hash) noexcept {
 return hash==BOX216_SHADER_HASH||hash==BOX227_SHADER_HASH||SupportsProxy(hash);
}
inline bool SupportsSceneryFade(std::string_view hash) noexcept {
 return hash=="2c2c8711e477d0ba2ceb9bdc493fc058f8f0bb3c0d497c8338d0e0e677631cfa"||SupportsFallback(hash);
}
}

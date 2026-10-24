# Isolated authority and actual native ABI association tests. The runtime/105
# extraction integration is maintained separately by the parent integrator.
foreach(NATIVE368_TEST native-cached368 native-cached-binding368)
 add_executable(${NATIVE368_TEST}-tests tests/${NATIVE368_TEST}-tests.cpp)
 target_include_directories(${NATIVE368_TEST}-tests PRIVATE .)
 target_compile_options(${NATIVE368_TEST}-tests PRIVATE /UNDEBUG /W4 /WX)
 add_test(NAME ${NATIVE368_TEST} COMMAND ${NATIVE368_TEST}-tests)
endforeach()

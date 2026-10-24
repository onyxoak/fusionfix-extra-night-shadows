set(marker372_source "${CMAKE_CURRENT_LIST_DIR}")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/marker372")
file(SHA256 "${marker372_source}/tests/car-lookup371-reference.inc" car371_sha)
file(SHA256 "${marker372_source}/tests/post371-reference.inc" post371_sha)
if(NOT car371_sha STREQUAL "4e38a5b127a3245a4b7d73067b29d4df5796894823e9914da7513ded608a719c" OR NOT post371_sha STREQUAL "ef1309c639b47f2ddf321132c9409d558a4ccf7903d1c0c44ee6575e4c6a2860")
 message(FATAL_ERROR "372 sealed371 marker baseline reference changed")
endif()
foreach(spec IN ITEMS
 "VehicleBoxes216Runtime.inc|// CAR_MARKER372_STATE_BEGIN|// CAR_MARKER372_STATE_END|car-state372.inc"
 "VehicleBoxes216Runtime.inc|// CAR_MARKER372_HELPERS_BEGIN|// CAR_MARKER372_HELPERS_END|car-helpers372.inc"
 "VehicleBoxes216Runtime.inc|void Lookup(|bool Exclude(|car-lookup372.inc"
 "VehicleBoxes216Runtime.inc|void Enable(|void Publish(|car-enable372.inc"
 "ProxyShadows278Runtime.inc|bool Clear(|void Capture(|proxy-clear372.inc"
 "ProxyShadows278Runtime.inc|void AfterDraw(|void PrepareHooks(|post372.inc"
 "ProxyShadows278Runtime.inc|bool EnablePostDraw372(|void Publish(|enable-post372.inc")
 string(REPLACE "|" ";" parts "${spec}")
 list(GET parts 0 input)
 list(GET parts 1 first)
 list(GET parts 2 last)
 list(GET parts 3 output)
 file(READ "${marker372_source}/${input}" body)
 string(FIND "${body}" "${first}" begin)
 string(FIND "${body}" "${last}" end)
 if(begin LESS 0 OR end LESS begin)
  message(FATAL_ERROR "372 actual marker function extraction missing: ${input}")
 endif()
 math(EXPR length "${end}-${begin}")
 string(SUBSTRING "${body}" ${begin} ${length} extracted)
 file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/marker372/${output}" "${extracted}")
endforeach()
file(READ "${CMAKE_CURRENT_BINARY_DIR}/marker372/post372.inc" post372)
string(REPLACE "VehicleBoxes216::AfterDraw372(device);" "/* deliberately broken car cleanup */" mutant372 "${post372}")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/marker372/post-mutant372.inc" "${mutant372}")
add_executable(marker-lifetime372-tests "${marker372_source}/tests/marker-lifetime372-tests.cpp" "${marker372_source}/external/zydis/Zydis.c")
target_include_directories(marker-lifetime372-tests PRIVATE "${marker372_source}" "${CMAKE_CURRENT_BINARY_DIR}/marker372" "${marker372_source}/external/zydis")
target_compile_options(marker-lifetime372-tests PRIVATE /UNDEBUG /W4 /WX /wd4201)
target_link_libraries(marker-lifetime372-tests PRIVATE bcrypt)
add_test(NAME marker-lifetime372 COMMAND marker-lifetime372-tests "${COMPAT199_GAME}" "${marker372_source}/../shader/deferred_lighting-base.fxc" "${PROXY278_OUTPUT}/deferred_lighting.fxc")

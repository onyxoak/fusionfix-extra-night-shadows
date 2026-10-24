set(FIXTURE373_DIR "${CMAKE_CURRENT_BINARY_DIR}/fixture373")
set(FIXTURE373_FILES fixture-prefix373.inc caster-current373.inc caster-old373.inc caster-mutant373.inc own-exclude373.inc fixture-hint373.inc real-copy373.inc last-error373.inc caster-before374.inc)
set(FIXTURE373_OUTPUTS)
foreach(name IN LISTS FIXTURE373_FILES)
 list(APPEND FIXTURE373_OUTPUTS "${FIXTURE373_DIR}/${name}")
endforeach()
add_custom_command(OUTPUT ${FIXTURE373_OUTPUTS}
 COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/Extract-FixtureCaster373.py" "${CMAKE_CURRENT_SOURCE_DIR}" "${FIXTURE373_DIR}"
 DEPENDS tests/Extract-FixtureCaster373.py standalone-runtime.cpp FixtureShadow244Runtime.inc LibertyLighting20Runtime.inc ModelLightCatalogRuntime20.inc
 core/ShadowCasterRuntime.inl tests/fixture-shadow244-tests.cpp tests/caster372-reference373.inc tests/caster373-reference374.inc FinalCaster374Runtime.inc core/FixturePassTrace326.hpp VERBATIM)
add_executable(fixture-caster373-tests tests/fixture-caster373-tests.cpp ${FIXTURE373_OUTPUTS})
target_include_directories(fixture-caster373-tests BEFORE PRIVATE "${FIXTURE373_DIR}" .)
target_compile_features(fixture-caster373-tests PRIVATE cxx_std_20)
target_compile_options(fixture-caster373-tests PRIVATE /UNDEBUG /W4 /WX)
add_test(NAME fixture-caster373 COMMAND fixture-caster373-tests)

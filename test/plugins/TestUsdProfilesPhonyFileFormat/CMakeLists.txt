add_library(TestUsdProfilesPhonyFileFormat SHARED plugin.cpp)
target_link_libraries(TestUsdProfilesPhonyFileFormat PUBLIC pxr::sdf pxr::tf usdProfiles)
file(
    GENERATE
    # The tests register the plugin from upstream's installed layout.
    OUTPUT "${_testDir}/UsdProfilesPlugins/lib/TestUsdProfilesPhonyFileFormat/Resources/plugInfo.json"
    INPUT plugInfo.json
)

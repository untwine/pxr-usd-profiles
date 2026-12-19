if (WIN32)
    # Patch CMake's 'add_test' to extend the DLL search path on Windows. Use the
    # target name associated with the test, if it is also a CMake target.

    macro(add_test)
        _add_test(${ARGV})

        cmake_parse_arguments("" "" "NAME" "" ${ARGV})
        if (TARGET ${_NAME})
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:${_NAME}>)
        else()
            set(DLL_DIRS $<TARGET_RUNTIME_DLL_DIRS:pyUsdProfiles>)
        endif()
        set(DLL_DIRS
            ${DLL_DIRS}
            "${onetbb_LIB_DIRS_RELEASE}"
            "${onetbb_BIN_DIRS_RELEASE}"
        )
        set_tests_properties(${_NAME}
            PROPERTIES ENVIRONMENT
            "PATH=$<JOIN:$<SHELL_PATH:${DLL_DIRS}>,\;>")
    endmacro()
endif()

# Test scripts are laid out per configuration, mirroring upstream's installed
# 'tests' directory.
set(_testDir "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")

add_subdirectory(plugins)

set(PATH_SEP $<IF:$<BOOL:${WIN32}>,$<SEMICOLON>,:>)

set(_plugins
    "$<TARGET_FILE_DIR:usdProfiles>/usd/usdProfiles/resources/plugInfo_$<CONFIG>.json"
    "$<TARGET_FILE_DIR:pxr::sdf>/usd/sdf/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::usd>/usd/usd/resources/plugInfo.json"
    "$<TARGET_FILE_DIR:pxr::ar>/usd/ar/resources/plugInfo.json"
)

set(_pythonPath
    "$<TARGET_FILE_DIR:pxr::pyTf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyGf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTrace>/../.."
    "$<TARGET_FILE_DIR:pxr::pyTs>/../.."
    "$<TARGET_FILE_DIR:pxr::pyVt>/../.."
    "$<TARGET_FILE_DIR:pxr::pyWork>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPlug>/../.."
    "$<TARGET_FILE_DIR:pxr::pyAr>/../.."
    "$<TARGET_FILE_DIR:pxr::pyKind>/../.."
    "$<TARGET_FILE_DIR:pxr::pySdf>/../.."
    "$<TARGET_FILE_DIR:pxr::pyPcp>/../.."
    "$<TARGET_FILE_DIR:pxr::pyUsd>/../.."
    "$<TARGET_FILE_DIR:pyUsdProfiles>/../.."
)

list(JOIN _plugins "${PATH_SEP}" _plugins)
list(JOIN _pythonPath "${PATH_SEP}" _pythonPath)

set(testWrapper
    "${Python_EXECUTABLE}"
    "${CMAKE_CURRENT_SOURCE_DIR}/testWrapper.py"
    "--env-var=PXR_PLUGINPATH_NAME=${_plugins}"
)

add_executable(testUsdProfilesRegistry testUsdProfilesRegistry.cpp)
target_link_libraries(testUsdProfilesRegistry PUBLIC pxr::tf pxr::js pxr::vt usdProfiles)
add_test(NAME testUsdProfilesRegistry
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdProfilesRegistry>"
        --testenv-dir=testUsdProfilesRegistry
)

add_executable(testUsdProfilesProfiles testUsdProfilesProfiles.cpp)
target_link_libraries(testUsdProfilesProfiles PUBLIC pxr::tf pxr::js pxr::vt pxr::sdf pxr::usd usdProfiles)
add_test(NAME testUsdProfilesProfiles
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdProfilesProfiles>"
        --testenv-dir=testUsdProfilesRegistry
)

add_executable(testUsdProfilesClaimsAPI testUsdProfilesClaimsAPI.cpp)
target_link_libraries(testUsdProfilesClaimsAPI PUBLIC pxr::tf pxr::vt pxr::sdf pxr::usd usdProfiles)
add_test(NAME testUsdProfilesClaimsAPI
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdProfilesClaimsAPI>"
)

add_executable(testUsdProfilesSchemaImplication testUsdProfilesSchemaImplication.cpp)
target_link_libraries(testUsdProfilesSchemaImplication PUBLIC pxr::tf pxr::vt pxr::sdf pxr::usd usdProfiles)
add_test(NAME testUsdProfilesSchemaImplication
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdProfilesSchemaImplication>"
)

add_executable(testUsdProfilesFileFormatImplication testUsdProfilesFileFormatImplication.cpp)
target_link_libraries(testUsdProfilesFileFormatImplication PUBLIC pxr::arch pxr::plug pxr::tf pxr::vt pxr::sdf pxr::usd usdProfiles)
# Next to the Python tests, where the test plugin is laid out.
set_target_properties(testUsdProfilesFileFormatImplication PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${_testDir}")
add_dependencies(testUsdProfilesFileFormatImplication TestUsdProfilesPhonyFileFormat)
add_test(NAME testUsdProfilesFileFormatImplication
    COMMAND ${testWrapper}
        "$<TARGET_FILE:testUsdProfilesFileFormatImplication>"
        --testenv-dir=testUsdProfilesFileFormatImplication
)

if(BUILD_PYTHON_BINDINGS)
    set(_scripts
        testUsdProfilesClaimsAPIPy.py
        testUsdProfilesFileFormatImplicationPy.py
        testUsdProfilesProfilesPy.py
        testUsdProfilesRegistryPy.py
        testUsdProfilesSchemaImplicationPy.py
    )
    foreach(_script ${_scripts})
        file(GENERATE OUTPUT "${_testDir}/${_script}" INPUT "${_script}")
    endforeach()

    list(APPEND testWrapper
        "--env-var=PYTHONPATH=${_pythonPath}"
    )

    add_test(NAME testUsdProfilesRegistryPy
        COMMAND ${testWrapper}
            "${_testDir}/testUsdProfilesRegistryPy.py"
            --testenv-dir=testUsdProfilesRegistry
    )

    add_test(NAME testUsdProfilesProfilesPy
        COMMAND ${testWrapper}
            "${_testDir}/testUsdProfilesProfilesPy.py"
            --testenv-dir=testUsdProfilesRegistry
    )

    add_test(NAME testUsdProfilesClaimsAPIPy
        COMMAND ${testWrapper}
            "${_testDir}/testUsdProfilesClaimsAPIPy.py"
    )

    add_test(NAME testUsdProfilesSchemaImplicationPy
        COMMAND ${testWrapper}
            "${_testDir}/testUsdProfilesSchemaImplicationPy.py"
    )

    add_test(NAME testUsdProfilesFileFormatImplicationPy
        COMMAND ${testWrapper}
            "${_testDir}/testUsdProfilesFileFormatImplicationPy.py"
            --testenv-dir=testUsdProfilesFileFormatImplication
    )
endif()

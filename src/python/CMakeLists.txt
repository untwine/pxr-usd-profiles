add_library(pyUsdProfiles SHARED
    module.cpp
    wrapClaimsAPI.cpp
    wrapProfileRegistry.cpp
    wrapProfilesDocUtils.cpp
    wrapTokens.cpp
)

set_target_properties(pyUsdProfiles
    PROPERTIES
        PREFIX ""
        OUTPUT_NAME _usdProfiles
        RUNTIME_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdProfiles"
        LIBRARY_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdProfiles"
        ARCHIVE_OUTPUT_DIRECTORY "$<CONFIG>/pxr/UsdProfiles"
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(pyUsdProfiles
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(pyUsdProfiles
    PUBLIC
        usdProfiles
        pxr::boost-python
)

if(NOT WIN32)
    set(_rpath_prefix "$ORIGIN")
    if(APPLE)
        set(_rpath_prefix "@loader_path")
    endif()

    if(SKBUILD)
        set(_pyUsdProfiles_rpath "${_rpath_prefix}/../.libs")
    else()
        file(RELATIVE_PATH _pyUsdProfiles_libdir_rel
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdProfiles"
            "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
        )
        set(_pyUsdProfiles_rpath "${_rpath_prefix}/${_pyUsdProfiles_libdir_rel}")
    endif()

    set_target_properties(pyUsdProfiles PROPERTIES INSTALL_RPATH "${_pyUsdProfiles_rpath}")
    if(NOT SKBUILD)
        set_target_properties(pyUsdProfiles PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
    endif()
endif()

if(WIN32)
    set_target_properties(pyUsdProfiles PROPERTIES SUFFIX ".pyd")
elseif(APPLE)
    set_target_properties(pyUsdProfiles PROPERTIES SUFFIX ".so")
endif()

if(MSVC)
    target_compile_options(pyUsdProfiles PRIVATE /bigobj)
endif()

target_compile_definitions(
    pyUsdProfiles
    PRIVATE
        BOOST_BIND_GLOBAL_PLACEHOLDERS
        BOOST_PYTHON_NO_PY_SIGNATURES
        MFB_PACKAGE_MODULE=UsdProfiles
        MFB_PACKAGE_NAME=usdProfiles
        MFB_ALT_PACKAGE_NAME=usdProfiles
)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:pyUsdProfiles>/__init__.py"
    INPUT "__init__.py"
)

install(
    TARGETS pyUsdProfiles EXPORT ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdProfiles
    RUNTIME DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdProfiles
)
install(
    FILES __init__.py
    DESTINATION ${CMAKE_INSTALL_PYTHON_LIBDIR}/pxr/UsdProfiles
)

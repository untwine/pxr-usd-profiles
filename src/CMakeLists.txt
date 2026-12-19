configure_file(
    pxr/usdProfiles/pxr.h.in
    ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdProfiles/pxr.h
    @ONLY
)

add_library(usdProfiles
    pxr/usdProfiles/claimsAPI.cpp
    pxr/usdProfiles/profileRegistry.cpp
    pxr/usdProfiles/profilesDocUtils.cpp
    pxr/usdProfiles/tokens.cpp
)

target_include_directories(usdProfiles
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# Compile features can only raise the effective standard, so this can't be
# undercut by a toolchain file that pre-sets CMAKE_CXX_STANDARD lower.
target_compile_features(usdProfiles PUBLIC cxx_std_17)

target_link_libraries(usdProfiles
    PUBLIC
        pxr::arch
        pxr::tf
        pxr::plug
        pxr::vt
        pxr::js
        pxr::sdf
        pxr::usd
)

if(SKBUILD AND APPLE)
    set_target_properties(usdProfiles PROPERTIES INSTALL_RPATH "@loader_path")
elseif(SKBUILD AND NOT WIN32)
    set_target_properties(usdProfiles PROPERTIES INSTALL_RPATH "$ORIGIN")
elseif(NOT WIN32)
    set_target_properties(usdProfiles PROPERTIES INSTALL_RPATH_USE_LINK_PATH TRUE)
endif()

if(BUILD_PYTHON_BINDINGS)
    target_sources(usdProfiles
        PRIVATE
            pxr/usdProfiles/moduleDeps.cpp
    )

    target_link_libraries(usdProfiles
        PUBLIC
            pxr::boost-python
    )

    add_subdirectory(python)
endif()

if (ENABLE_PRECOMPILED_HEADERS)
    target_precompile_headers(usdProfiles
        PRIVATE
            pxr/usdProfiles/pch.h
    )
endif()

if(MSVC)
    target_compile_options(usdProfiles PRIVATE /bigobj)
endif()

set_target_properties(usdProfiles
    PROPERTIES
        POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME "PxrUsdProfiles"
)

target_compile_definitions(usdProfiles
    PRIVATE
        USDPROFILES_EXPORTS=1
        MFB_PACKAGE_MODULE=UsdProfiles
        MFB_PACKAGE_NAME=usdProfiles
        MFB_ALT_PACKAGE_NAME=usdProfiles
)

if(SKBUILD)
    set(_lib_prefix "../../.libs/")
    set(_build_dir "../pluginfo/usdProfiles/resources")
else()
    set(_lib_prefix "../../")
    set(_build_dir "usd/usdProfiles/resources")
endif()

set(PLUG_INFO_LIBRARY_PATH "${_lib_prefix}$<TARGET_FILE_NAME:usdProfiles>")
configure_file(pxr/usdProfiles/plugInfo.json plugInfo.json @ONLY)

file(
    GENERATE
    OUTPUT "$<TARGET_FILE_DIR:usdProfiles>/usd/usdProfiles/resources/plugInfo_$<CONFIG>.json"
    INPUT "${CMAKE_CURRENT_BINARY_DIR}/plugInfo.json"
)

# The schema registry reads generatedSchema.usda next to plugInfo.json.
add_custom_command(TARGET usdProfiles POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/pxr/usdProfiles/generatedSchema.usda"
        "$<TARGET_FILE_DIR:usdProfiles>/usd/usdProfiles/resources/generatedSchema.usda"
)

install(
    FILES "$<TARGET_FILE_DIR:usdProfiles>/usd/usdProfiles/resources/plugInfo_$<CONFIG>.json"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
    RENAME plugInfo.json
)

install(
    FILES pxr/usdProfiles/generatedSchema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}"
)

install(
    FILES pxr/usdProfiles/schema.usda
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/${_build_dir}/usdProfiles"
)

target_sources(usdProfiles
    PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_BINARY_DIR}
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/pxr/usdProfiles/pxr.h
            pxr/usdProfiles/api.h
            pxr/usdProfiles/claimsAPI.h
            pxr/usdProfiles/profileRegistry.h
            pxr/usdProfiles/profilesDocUtils.h
            pxr/usdProfiles/tokens.h
)

install(
    TARGETS usdProfiles EXPORT ${PROJECT_NAME}
    FILE_SET public_headers
    RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(EXPORT ${PROJECT_NAME}
    FILE pxr-usd-profiles-targets.cmake
    NAMESPACE pxr::
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/cmake/pxr-usd-profiles
)

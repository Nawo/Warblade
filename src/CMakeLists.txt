file(GLOB SOURCES CONFIGURE_DEPENDS *.cpp)

add_executable(WarbladeApp ${SOURCES})

target_link_libraries(WarbladeApp PRIVATE
    sfml-graphics
    sfml-audio
    sfml-network
    sfml-window
    sfml-system
)

# Same layout as the release package: build/bin/WarbladeApp next to build/Textures etc.
# ($<1:...> stops multi-config generators from adding a Debug/Release subfolder.)
set_target_properties(WarbladeApp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>"
)

if(WIN32)
    # No console window; sfml-main provides WinMain.
    set_target_properties(WarbladeApp PROPERTIES WIN32_EXECUTABLE ON)
    target_link_libraries(WarbladeApp PRIVATE sfml-main)

    # sfml-audio needs OpenAL at runtime, even when SFML itself is static.
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll")
    else()
        set(OPENAL_DLL "${sfml_SOURCE_DIR}/extlibs/bin/x86/openal32.dll")
    endif()
    add_custom_command(TARGET WarbladeApp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${OPENAL_DLL}" "$<TARGET_FILE_DIR:WarbladeApp>"
    )
    install(FILES "${OPENAL_DLL}" DESTINATION bin COMPONENT game)
endif()

if(APPLE)
    # Warblade.app: assets in Contents/Resources, SFML's audio/font frameworks in Contents/Frameworks.
    file(GLOB_RECURSE ASSET_FILES RELATIVE "${PROJECT_SOURCE_DIR}"
        "${PROJECT_SOURCE_DIR}/Textures/*" "${PROJECT_SOURCE_DIR}/Sounds/*" "${PROJECT_SOURCE_DIR}/Fonts/*")
    list(FILTER ASSET_FILES EXCLUDE REGEX "\\.DS_Store$")
    foreach(asset IN LISTS ASSET_FILES)
        get_filename_component(asset_dir "${asset}" DIRECTORY)
        set(asset_path "${PROJECT_SOURCE_DIR}/${asset}")
        target_sources(WarbladeApp PRIVATE "${asset_path}")
        set_source_files_properties("${asset_path}" PROPERTIES MACOSX_PACKAGE_LOCATION "Resources/${asset_dir}")
    endforeach()

    set_target_properties(WarbladeApp PROPERTIES
        MACOSX_BUNDLE ON
        OUTPUT_NAME Warblade
        MACOSX_BUNDLE_BUNDLE_NAME Warblade
        MACOSX_BUNDLE_GUI_IDENTIFIER io.github.nawo.warblade
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION}
        BUILD_WITH_INSTALL_RPATH ON
        INSTALL_RPATH "@executable_path"   # SFML references @rpath/../Frameworks/*.framework
    )

    set(SFML_FRAMEWORKS freetype OpenAL FLAC ogg vorbis vorbisenc vorbisfile)
    set(copy_frameworks)
    foreach(fw IN LISTS SFML_FRAMEWORKS)
        list(APPEND copy_frameworks COMMAND ditto
            "${sfml_SOURCE_DIR}/extlibs/libs-osx/Frameworks/${fw}.framework"
            "$<TARGET_BUNDLE_CONTENT_DIR:WarbladeApp>/Frameworks/${fw}.framework")
    endforeach()
    add_custom_command(TARGET WarbladeApp POST_BUILD
        ${copy_frameworks}
        COMMAND codesign --force --deep --sign - "$<TARGET_BUNDLE_DIR:WarbladeApp>"
        VERBATIM
    )

    install(TARGETS WarbladeApp BUNDLE DESTINATION . COMPONENT game)
else()
    install(TARGETS WarbladeApp RUNTIME DESTINATION bin COMPONENT game)
endif()

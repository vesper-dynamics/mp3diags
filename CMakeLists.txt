cmake_minimum_required(VERSION 3.16)

project(mp3diags VERSION 1.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Xml Network LinguistTools Core5Compat)
find_package(ZLIB REQUIRED)
find_package(Boost REQUIRED CONFIG COMPONENTS program_options serialization)

file(GLOB TS_FILES "src/translations/*.ts")

if(WIN32)
    enable_language(RC)
    set(WIN32_RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/MP3DiagsIcon.rc)
endif()

# ---------------------------------------------------------------------------
# Standalone core library (zero QtWidgets / Network / Xml dependencies)
# ---------------------------------------------------------------------------
set(MP3DIAGS_CORE_SOURCES
    src/ApeStream.cpp
    src/ApeStream.h
    src/CbException.cpp
    src/CbException.h
    src/CommonTypes.cpp
    src/CommonTypes.h
    src/CoreRuntime.cpp
    src/CoreRuntime.h
    src/DataStream.cpp
    src/DataStream.h
    src/FileEnum.cpp
    src/FileEnum.h
    src/fstream_unicode.cpp
    src/fstream_unicode.h
    src/Helpers.cpp
    src/Helpers.h
    src/Id3Transf.cpp
    src/Id3Transf.h
    src/Id3V230Stream.cpp
    src/Id3V230Stream.h
    src/Id3V240Stream.cpp
    src/Id3V240Stream.h
    src/Id3V2Stream.cpp
    src/Id3V2Stream.h
    src/LyricsStream.cpp
    src/LyricsStream.h
    src/Mp3Manip.cpp
    src/Mp3Manip.h
    src/MpegFrame.cpp
    src/MpegFrame.h
    src/MpegStream.cpp
    src/MpegStream.h
    src/Notes.cpp
    src/Notes.h
    src/OsFile.cpp
    src/OsFile.h
    src/PausableThread.cpp
    src/PausableThread.h
    src/SerSupport.cpp
    src/SerSupport.h
    src/StructuralTransformation.cpp
    src/StructuralTransformation.h
    src/Transformation.cpp
    src/Transformation.h
    src/Version.cpp
    src/Version.h
)

add_library(mp3diags_core STATIC ${MP3DIAGS_CORE_SOURCES})
add_library(mp3diags::core ALIAS mp3diags_core)

target_include_directories(mp3diags_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)

target_link_libraries(mp3diags_core PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Core5Compat
    ZLIB::ZLIB
    Boost::serialization
)

if(WIN32)
    target_compile_definitions(mp3diags_core PUBLIC
        _UNICODE
        UNICODE
        BOOST_ALL_DYN_LINK
        _CRT_SECURE_NO_WARNINGS
    )
endif()

# ---------------------------------------------------------------------------
# Qt 6 desktop application
# ---------------------------------------------------------------------------
set(MP3DIAGS_GUI_SOURCES
    src/About.ui
    src/AboutDlgImpl.cpp
    src/AboutDlgImpl.h
    src/CheckedDir.cpp
    src/CheckedDir.h
    src/ColumnResizer.cpp
    src/ColumnResizer.h
    src/CommonData.cpp
    src/CommonData.h
    src/Config.ui
    src/ConfigDlgImpl.cpp
    src/ConfigDlgImpl.h
    src/Debug.ui
    src/DebugDlgImpl.cpp
    src/DebugDlgImpl.h
    src/DirFilter.ui
    src/DirFilterDlgImpl.cpp
    src/DirFilterDlgImpl.h
    src/DoubleList.cpp
    src/DoubleList.h
    src/DoubleListWdg.ui
    src/Export.ui
    src/ExportDlgImpl.cpp
    src/ExportDlgImpl.h
    src/ExternalTool.ui
    src/ExternalToolDlgImpl.cpp
    src/ExternalToolDlgImpl.h
    src/FilesModel.cpp
    src/FilesModel.h
    src/FullSizeImgDlg.cpp
    src/FullSizeImgDlg.h
    src/LogModel.cpp
    src/LogModel.h
    src/main.cpp
    src/MainForm.ui
    src/MainFormDlgImpl.cpp
    src/MainFormDlgImpl.h
    src/Mp3TransformThread.cpp
    src/Mp3TransformThread.h
    src/MultiLineTvDelegate.cpp
    src/MultiLineTvDelegate.h
    src/NoteFilter.ui
    src/NoteFilterDlgImpl.cpp
    src/NoteFilterDlgImpl.h
    src/NotesModel.cpp
    src/NotesModel.h
    src/Palette.ui
    src/PaletteDlgImpl.cpp
    src/PaletteDlgImpl.h
    src/Scan.ui
    src/ScanDlgImpl.cpp
    src/ScanDlgImpl.h
    src/SessionEditor.ui
    src/SessionEditorDlgImpl.cpp
    src/SessionEditorDlgImpl.h
    src/Sessions.ui
    src/SessionsDlgImpl.cpp
    src/SessionsDlgImpl.h
    src/StoredSettings.cpp
    src/StoredSettings.h
    src/StreamsModel.cpp
    src/StreamsModel.h
    src/TagReadPanel.cpp
    src/TagReadPanel.h
    src/ThreadRunner.ui
    src/ThreadRunnerDlgImpl.cpp
    src/ThreadRunnerDlgImpl.h
    src/Translation.cpp
    src/Translation.h
    src/UiHelpers.cpp
    src/UniqueNotesModel.cpp
    src/UniqueNotesModel.h
    src/Widgets.cpp
    src/Widgets.h
    ${TS_FILES}
)

qt_add_resources(PROJECT_RESOURCES src/Mp3Diags.qrc)
set_source_files_properties(${TS_FILES} PROPERTIES OUTPUT_LOCATION ".")
qt_add_translation(QM_FILES ${TS_FILES})

add_executable(mp3diags
    ${MP3DIAGS_GUI_SOURCES}
    ${PROJECT_RESOURCES}
    ${QM_FILES}
    ${WIN32_RESOURCES}
)

target_link_libraries(mp3diags PRIVATE
    mp3diags::core
    Qt6::Widgets
    Qt6::Xml
    Qt6::Network
    Boost::program_options
)

set_target_properties(mp3diags PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS mp3diags
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(mp3diags)

# ---------------------------------------------------------------------------
# Headless core library tests
# ---------------------------------------------------------------------------
enable_testing()
add_executable(mp3diags_core_test tests/core_smoke_test.cpp)
target_link_libraries(mp3diags_core_test PRIVATE mp3diags::core)
add_test(NAME mp3diags_core_smoke COMMAND mp3diags_core_test)

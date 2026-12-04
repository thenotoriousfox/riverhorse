find_package(Qt6 6.7.2 COMPONENTS Core Gui Widgets LinguistTools REQUIRED OPTIONAL_COMPONENTS GuiPrivate)

include(CopyBaseTranslations)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(SRCS
  aboutdialog.cpp
  aboutdialog.h
  aboutdialog.ui
  achievementlogindialog.cpp
  achievementlogindialog.h
  achievementlogindialog.ui
  achievementsettingswidget.cpp
  achievementsettingswidget.h
  achievementsettingswidget.ui
  advancedsettingswidget.cpp
  advancedsettingswidget.h
  advancedsettingswidget.ui
  audioexpansionsettingsdialog.ui
  audiosettingswidget.cpp
  audiosettingswidget.h
  audiosettingswidget.ui
  audiostretchsettingsdialog.ui
  autoupdaterdialog.cpp
  autoupdaterdialog.h
  autoupdaterdialog.ui
  biossettingswidget.cpp
  biossettingswidget.h
  biossettingswidget.ui
  cheatcodeeditordialog.cpp
  cheatcodeeditordialog.h
  cheatcodeeditordialog.ui
  cheatmanagerwindow.cpp
  cheatmanagerwindow.h
  cheatmanagerwindow.ui
  collapsiblewidget.cpp
  collapsiblewidget.h
  colorpickerbutton.cpp
  colorpickerbutton.h
  consolesettingswidget.cpp
  consolesettingswidget.h
  consolesettingswidget.ui
  controllerbindingwidget_analog_controller.ui
  controllerbindingwidget_analog_joystick.ui
  controllerbindingwidget_digital_controller.ui
  controllerbindingwidget_guncon.ui
  controllerbindingwidget_justifier.ui
  controllerbindingwidget_mouse.ui
  controllerbindingwidget_negcon.ui
  controllerbindingwidget_negconrumble.ui
  controllerbindingwidgets.cpp
  controllerbindingwidgets.h
  controllerbindingwidget.ui
  controllerglobalsettingswidget.cpp
  controllerglobalsettingswidget.h
  controllerglobalsettingswidget.ui
  controllerledsettingsdialog.ui
  controllermacroeditwidget.ui
  controllermacrowidget.ui
  controllersettingswindow.cpp
  controllersettingswindow.h
  controllersettingswindow.ui
  controllersettingwidgetbinder.h
  coverdownloaddialog.cpp
  coverdownloaddialog.h
  coverdownloaddialog.ui
  debuggeraddbreakpointdialog.ui
  debuggermodels.cpp
  debuggermodels.h
  debuggerwindow.cpp
  debuggerwindow.h
  debuggerwindow.ui
  displaywidget.cpp
  displaywidget.h
  emptygamelistwidget.ui
  emulationsettingswidget.cpp
  emulationsettingswidget.h
  emulationsettingswidget.ui
  gamedetailspanel.cpp
  gamedetailspanel.h
  gamedetailspanel.ui
  foldersettingswidget.cpp
  foldersettingswidget.h
  foldersettingswidget.ui
  gamelistmodel.cpp
  gamelistmodel.h
  gamelistrefreshthread.cpp
  gamelistrefreshthread.h
  gamelistsettingswidget.cpp
  gamelistsettingswidget.h
  gamelistsettingswidget.ui
  gamelistwidget.cpp
  gamelistwidget.h
  gamelistwidget.ui
  gamepatchsettingswidget.cpp
  gamepatchsettingswidget.h
  gamesummarywidget.cpp
  gamesummarywidget.h
  gamesummarywidget.ui
  graphicssettingswidget.cpp
  graphicssettingswidget.h
  graphicssettingswidget.ui
  hotkeysettingswidget.cpp
  hotkeysettingswidget.h
  inputbindingdialog.cpp
  inputbindingdialog.h
  inputbindingdialog.ui
  inputbindingwidgets.cpp
  inputbindingwidgets.h
  interfacesettingswidget.cpp
  interfacesettingswidget.h
  interfacesettingswidget.ui
  logwindow.cpp
  logwindow.h
  mainwindow.cpp
  mainwindow.h
  mainwindow.ui
  memorycardeditorwindow.cpp
  memorycardeditorwindow.h
  memorycardeditorwindow.ui
  memorycardsettingswidget.cpp
  memorycardsettingswidget.h
  memoryscannerwindow.cpp
  memoryscannerwindow.h
  memoryscannerwindow.ui
  memoryviewwidget.cpp
  memoryviewwidget.h
  netplaycreatesessiondialog.ui
  netplaydialogs.cpp
  netplaydialogs.h
  netplayjoinsessiondialog.ui
  netplaylobbywindow.ui
  postprocessingsettingswidget.cpp
  postprocessingsettingswidget.h
  postprocessingchainconfigwidget.ui
  qthost.cpp
  qthost.h
  qtkeycodes.cpp
  qtprogresscallback.cpp
  qtprogresscallback.h
  qtthemes.cpp
  qttranslations.cpp
  qtutils.cpp
  qtutils.h
  recentgamesshelf.cpp
  recentgamesshelf.h
  resource.h
  savesyncsettingswidget.cpp
  savesyncsettingswidget.h
  savesyncsettingswidget.ui
  selectdiscdialog.cpp
  selectdiscdialog.h
  selectdiscdialog.ui
  settingswindow.cpp
  settingswindow.h
  settingswindow.ui
  settingwidgetbinder.h
  setupwizarddialog.cpp
  setupwizarddialog.h
  setupwizarddialog.ui
)

set(TS_FILES
  translations/riverhorse-qt_de.ts
  translations/riverhorse-qt_en.ts
  translations/riverhorse-qt_es.ts
  translations/riverhorse-qt_es-ES.ts
  translations/riverhorse-qt_fr.ts
  translations/riverhorse-qt_he.ts
  translations/riverhorse-qt_id.ts
  translations/riverhorse-qt_it.ts
  translations/riverhorse-qt_ja.ts
  translations/riverhorse-qt_ko.ts
  translations/riverhorse-qt_nl.ts
  translations/riverhorse-qt_pl.ts
  translations/riverhorse-qt_pt-BR.ts
  translations/riverhorse-qt_pt-PT.ts
  translations/riverhorse-qt_ru.ts
  translations/riverhorse-qt_tr.ts
  translations/riverhorse-qt_zh-CN.ts
)

add_executable(riverhorse ${SRCS} ${QM_FILES})
target_precompile_headers(riverhorse PRIVATE "pch.h")
target_include_directories(riverhorse PRIVATE "${Qt6Gui_PRIVATE_INCLUDE_DIRS}" "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(riverhorse PRIVATE core common imgui minizip scmversion Qt6::Core Qt6::Gui Qt6::Widgets)
if(TARGET Qt6::GuiPrivate)
  target_link_libraries(riverhorse PRIVATE Qt6::GuiPrivate)
endif()

# Our Qt builds may have exceptions on, so force them off.
target_compile_definitions(riverhorse PRIVATE QT_NO_EXCEPTIONS)

add_core_resources(riverhorse)

if(WIN32)
  target_sources(riverhorse PRIVATE
    riverhorse-qt.rc
    vcruntimecheck.cpp
  )

  set_target_properties(riverhorse PROPERTIES
    WIN32_EXECUTABLE TRUE
    DEBUG_POSTFIX "-debug")

  get_target_property(QT_CORE_DLL Qt6::Core IMPORTED_LOCATION_RELEASE)
  get_filename_component(QT_DLL_DIR "${QT_CORE_DLL}" DIRECTORY)
  get_filename_component(QT_PLUGINS_DIR "${QT_DLL_DIR}/../plugins" ABSOLUTE)
  set(QT_DLLS Qt6Core Qt6Gui Qt6Widgets Qt6Svg)
  list(TRANSFORM QT_DLLS PREPEND "${QT_DLL_DIR}/")
  list(TRANSFORM QT_DLLS APPEND ".dll")
  add_custom_command(TARGET riverhorse POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${QT_DLLS} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
  )
  file(GLOB_RECURSE QT_PLUGIN_DLLS RELATIVE "${QT_PLUGINS_DIR}" "${QT_PLUGINS_DIR}/*.dll")
  foreach(QT_PLUGIN_DLL IN LISTS QT_PLUGIN_DLLS)
    get_filename_component(QT_PLUGIN_SUBDIR "${QT_PLUGIN_DLL}" DIRECTORY)
    add_custom_command(TARGET riverhorse POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/QtPlugins/${QT_PLUGIN_SUBDIR}"
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "${QT_PLUGINS_DIR}/${QT_PLUGIN_DLL}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/QtPlugins/${QT_PLUGIN_SUBDIR}"
    )
  endforeach()
  add_custom_command(TARGET riverhorse POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/qt.conf.win" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/qt.conf"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/data/LICENSE.txt" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
  )

  set(DEPS_TO_COPY cpuinfo.dll discord-rpc.dll freetype.dll harfbuzz.dll libjpeg.dll libpng16.dll libsharpyuv.dll libwebp.dll
                   SDL3.dll shaderc_shared.dll soundtouch.dll spirv-cross-c-shared.dll zstd.dll)
  # zlib 1.4 changed the Windows shared library filename.
  if(EXISTS "${CMAKE_PREFIX_PATH}/bin/libz.dll")
    list(APPEND DEPS_TO_COPY libz.dll)
  else()
    list(APPEND DEPS_TO_COPY zlib1.dll)
  endif()
  foreach(DEP ${DEPS_TO_COPY})
    list(APPEND DEP_BINS "${CMAKE_PREFIX_PATH}/bin/${DEP}")
  endforeach()
  add_custom_command(TARGET riverhorse POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${DEP_BINS} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
  )
  if(CMAKE_BUILD_TYPE MATCHES "Debug")
    get_property(WINPIXEVENTRUNTIME_DLL TARGET WinPixEventRuntime::WinPixEventRuntime PROPERTY IMPORTED_LOCATION)
    message(STATUS WP "${WINPIXEVENTRUNTIME_DLL}")
    add_custom_command(TARGET riverhorse POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different "${WINPIXEVENTRUNTIME_DLL}" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    )
  endif()
elseif(APPLE)
  # Don't generate a bundle for XCode, it makes code signing fail...
  if(NOT CMAKE_GENERATOR MATCHES "Xcode")
    get_scm_version()
    set(BUNDLE_PATH ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Riverhorse.app)
    set_target_properties(riverhorse PROPERTIES
      MACOSX_BUNDLE true
      MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in
      OUTPUT_NAME Riverhorse
    )

    # Inject Qt Libraries into bundle.
    if(NOT SKIP_POSTPROCESS_BUNDLE)
      find_program(MACDEPLOYQT_EXE macdeployqt HINTS "${QT_BINARY_DIRECTORY}")
      add_custom_target(riverhorse-postprocess-bundle ALL
        COMMAND "${MACDEPLOYQT_EXE}" "${BUNDLE_PATH}" -no-strip
      )
      add_dependencies(riverhorse-postprocess-bundle riverhorse)
    endif()
  endif()

  # Copy icon into the bundle
  target_sources(riverhorse PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Riverhorse.icns")
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Riverhorse.icns" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
endif()

# Compile qrc to a binary file.
if(NOT APPLE)
  set(RCC_FILE "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/resources/riverhorse-qt.rcc")
  qt_add_binary_resources(riverhorse-rcc resources/riverhorse-qt.qrc DESTINATION ${RCC_FILE} OPTIONS -no-compress)
  add_dependencies(riverhorse riverhorse-rcc)
else()
  set(RCC_FILE "${CMAKE_CURRENT_BINARY_DIR}/riverhorse-qt.rcc")
  qt_add_binary_resources(riverhorse-rcc resources/riverhorse-qt.qrc DESTINATION ${RCC_FILE} OPTIONS -no-compress)
  add_dependencies(riverhorse riverhorse-rcc)
  target_sources(riverhorse PRIVATE ${RCC_FILE})
  set_source_files_properties(${RCC_FILE} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
endif()


# Translation setup.
qt_add_lrelease(riverhorse TS_FILES ${TS_FILES} QM_FILES_OUTPUT_VARIABLE QM_FILES)
if(NOT APPLE)
  set(QM_OUTPUT_DIR "$<TARGET_FILE_DIR:riverhorse>/translations")
  add_custom_command(TARGET riverhorse POST_BUILD COMMAND "${CMAKE_COMMAND}" -E make_directory "${QM_OUTPUT_DIR}")
  foreach (QM_FILE IN LISTS QM_FILES)
    get_filename_component(QM_FILE_NAME ${QM_FILE} NAME)
    add_custom_command(TARGET riverhorse POST_BUILD COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${QM_FILE}" "${QM_OUTPUT_DIR}/${QM_FILE_NAME}")
  endforeach()
else()
  foreach (QM_FILE IN LISTS QM_FILES)
    target_sources(riverhorse PRIVATE ${QM_FILE})
    set_source_files_properties(${QM_FILE} PROPERTIES MACOSX_PACKAGE_LOCATION Resources/translations)
  endforeach()
endif()
copy_base_translations(riverhorse)

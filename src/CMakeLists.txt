#   CMakeLists.txt
#   C-Menu - A User Interface Toolkit
#   Copyright © Bill Waller 2025, 2026
#   MIT License
#   billxwaller@gmail.com
#   7t5x0xbwlf

cmake_minimum_required(VERSION 4.1)

set (CMAKE_C_STANDARD 23)
set (CMAKE_C_STANDARD_REQUIRED ON)

set(UI "NCURSES_UI" CACHE STRING "UI Backend selection: NCURSES_UI or
NOTCURSES_UI")
set_property(CACHE UI PROPERTY STRINGS NCURSES_UI NOTCURSES_UI)

add_compile_options(
    -O3 -g3 -fPIC -pthread -fno-omit-frame-pointer -rdynamic
    -Wall -Wextra -Wshadow -Wpointer-arith -Wstrict-prototypes
    -Wmissing-prototypes -Wmissing-declarations -Werror
)

if(UI)
    add_compile_definitions(${UI})
else()
    add_compile_definitions(NOTCURSES_UI)
endif()

find_package(PkgConfig REQUIRED)


# Find Gettext Tools natively
find_package(Gettext REQUIRED)
# Standard glibc includes gettext inside libc,
# but look for an explicit external bin if present

if(UI STREQUAL "NOTCURSES_UI")
    pkg_check_modules(UI_DEPS REQUIRED notcurses)
else()
    pkg_check_modules(UI_DEPS REQUIRED panelw ncursesw)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Release' as none was specified.")
    set(CMAKE_BUILD_TYPE
      "Release"
      CACHE STRING "Choose the type of build." FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release"
                                               "MinSizeRel" "RelWithDebInfo")
endif()

add_link_options($<$<CONFIG:RELEASE>:-s>)

set(CMAKE_INSTALL_PREFIX
    "$ENV{HOME}/menuapp"
    CACHE PATH "Install path prefix" FORCE)

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

project(
  CMenu
  VERSION 0.2.9
  LANGUAGES C)

set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "$ORIGIN/../lib64")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_INSTALL_REMOVE_ENVIRONMENT_RPATH TRUE)
include(GNUInstallDirs)

configure_file("${PROJECT_SOURCE_DIR}/include/version.h.in"
               "${PROJECT_SOURCE_DIR}/include/version.h")

# Keep compile_commands.json inside the build tree to keep your source tree pristine
# Your editor/clangd will discover this automatically if you symlink it once to the root

include_directories("${PROJECT_SOURCE_DIR}/include"
                    "${PROJECT_SOURCE_DIR}/ui")

file (GLOB SOURCES "*.c" "ui/ui_*.c")

# Pre-declare target shared library
if(UI STREQUAL "NOTCURSES_UI")
    add_library(cm SHARED exec.c futil.c scriou.c sig.c
        ui/ui_notcurses.c ui/ui_notcurses_display.c ui/ui_notcurses_input.c
        ui/ui_common.c)
else()
    add_library(cm SHARED exec.c futil.c scriou.c sig.c
        ui/ui_ncurses.c ui/ui_ncurses_display.c ui/ui_ncurses_input.c
        ui/ui_common.c)
endif()
set_target_properties(cm PROPERTIES VERSION ${PROJECT_VERSION}
                                  SOVERSION ${PROJECT_VERSION_MAJOR})

target_link_libraries(cm PUBLIC ${UI_DEPS_LIBRARIES} -lm)
target_compile_options(cm PRIVATE ${UI_DEPS_CFLAGS_OTHER})

if(INTL_LIBRARY)
    target_link_libraries(cm PUBLIC ${INTL_LIBRARY})
endif()

set(COMMON_SRCS
    cm_fields.c
    curskeys.c
    fields.c
    form_engine.c
    init_view.c
    menu_engine.c
    parse_menu_desc.c
    pick_engine.c
    popups.c
    view_engine.c
    init.c
    mem.c)
add_library(CMenu OBJECT ${COMMON_SRCS})

add_executable(menu menu.c)
set_target_properties(menu PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_sources(menu PRIVATE $<TARGET_OBJECTS:CMenu>)
target_link_libraries(menu cm ${LIBS} -lm)

# Conditional UI Code Injection via robust Target Property Methods
if(UI STREQUAL "NCURSES_UI")
    target_sources(cm PRIVATE
        ui/ui_ncurses.c
        ui/ui_ncurses_display.c
        ui/ui_ncurses_input.c
        ui/ui_layout.c
        ui/ui_common.c
    )
    target_compile_options(cm PRIVATE -Wall -Wextra)
    target_compile_definitions(cm PUBLIC -DNCURSES_UI -DNCURSES_UI -DUAL_LEGACY_COMPAT)
    target_compile_definitions(CMenu PUBLIC -DNCURSES_UI -DNCURSES_UI -DUAL_LEGACY_COMPAT)
    target_compile_definitions(menu PUBLIC -DNCURSES_UI -DNCURSES_UI -DUAL_LEGACY_COMPAT)

elseif(UI STREQUAL "NOTCURSES_UI")
    target_sources(cm PRIVATE
        ui/ui_notcurses.c
        ui/ui_notcurses_display.c
        ui/ui_notcurses_input.c
        ui/ui_layout.c
        ui/ui_common.c
    )
    target_compile_options(cm PRIVATE -Wall -Wextra)
    target_compile_definitions(cm PUBLIC -DNOTCURSES_UI)
    target_compile_definitions(CMenu PUBLIC -DNOTCURSES_UI)
    target_compile_definitions(menu PUBLIC -DNOTCURSES_UI)
    target_link_libraries(cm PUBLIC tinfo)
endif()

# Bind localized text definitions to every target
# Informs C code where to search for installed *.mo translation files at runtime
foreach(target_element cm CMenu menu)
    target_compile_definitions(${target_element} PRIVATE
        PACKAGE="CMenu"
        LOCALEDIR="${CMAKE_INSTALL_PREFIX}/share/locale"
    )
endforeach()

# Process Translation Catalogs Automatically (.po -> .mo compilation step)
# file(GLOB PO_FILES "${PROJECT_SOURCE_DIR}/po/*.po")
# if(PO_FILES)
#     gettext_process_po_files(LANGUAGES ${PO_FILES} TARGET cm)
# endif()

# Core Target Executables
add_executable(enterchr enterchr.c)
set_target_properties(enterchr PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(enterchr cm ${LIBS} -lm)

add_executable(enterstr enterstr.c)
set_target_properties(enterstr PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(enterstr cm ${LIBS} -lm)

add_executable(amort amort.c)
set_target_properties(amort PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(amort cm ${LIBS} -lm)

add_executable(iloan iloan.c)
set_target_properties(iloan PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(iloan cm ${LIBS} -lm)

add_executable(lf lf.c)
set_target_properties(lf PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(lf cm ${LIBS} -pthread -lm)

add_executable(detach detach.c)
set_target_properties(detach PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(detach cm ${LIBS})

add_executable(rsh rsh.c)
target_link_libraries(rsh)

add_executable(rsh_static rsh.c)
target_link_options(rsh_static PRIVATE -static)

add_executable(rsh_pam rsh.c)
target_compile_definitions(rsh_pam PRIVATE -DRSH_PAM)
target_link_libraries(rsh_pam pam pam_misc)

install(
  TARGETS rsh rsh_static rsh_pam
  RUNTIME
    DESTINATION bin
    PERMISSIONS
      OWNER_READ
      OWNER_WRITE
      OWNER_EXECUTE
      GROUP_EXECUTE
      WORLD_EXECUTE
      SETUID
      SETGID)

add_executable(stripansi stripansi.c)
set_target_properties(stripansi PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(stripansi cm ${LIBS})

add_executable(whence whence.c)
set_target_properties(whence PROPERTIES BUILD_WITH_INSTALL_RPATH TRUE)
target_link_libraries(whence cm ${LIBS})

add_executable(timer timer.c)
set_target_properties(timer PROPERTIES BUILD_WITH_INSTALL_RPATH FALSE)
target_link_libraries(timer cm ${LIBS})

# Primary Installation Target Rules
install(
  TARGETS menu
          detach
          enterchr
          enterstr
          amort
          iloan
          lf
          stripansi
          timer
          whence
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(
  CODE "
  set(APP_PATH \"\$ENV{DESTDIR}\${CMAKE_INSTALL_PREFIX}/bin/menu\")
  set(SYMLINK_PATH \"\$ENV{DESTDIR}\${CMAKE_INSTALL_PREFIX}/bin\")
  execute_process(COMMAND \${CMAKE_COMMAND} -E create_symlink \${APP_PATH} \${SYMLINK_PATH}/form)
  execute_process(COMMAND \${CMAKE_COMMAND} -E create_symlink \${APP_PATH} \${SYMLINK_PATH}/pick)
  execute_process(COMMAND \${CMAKE_COMMAND} -E create_symlink \${APP_PATH} \${SYMLINK_PATH}/view)
  execute_process(COMMAND \${CMAKE_COMMAND} -E create_symlink \${APP_PATH} \${SYMLINK_PATH}/ckeys)
")

target_include_directories(
  cm PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<INSTALL_INTERFACE:include>)

install(
  TARGETS cm
  DESTINATION lib64
  EXPORT cm_export)


install(
  EXPORT cm_export
  DESTINATION lib64/cmake/cm
  FILE cmConfig.cmake)

file(GLOB HEADERS "include/*.h")
install(FILES ${HEADERS} DESTINATION include)

# ------------------------------------------------------------------

include(GNUInstallDirs)

find_program(PANDOC_EXECUTABLE pandoc REQUIRED)
find_program(GZIP_EXECUTABLE gzip REQUIRED)

set(MAN1_PAGES
    cmenu
    form
    lf
    pick
    rsh
    timer
    view
    whence
    detach
    merge_ls_solors
)

set(MAN1_OUTPUTS "")

foreach(page IN LISTS MAN1_PAGES)
    set(src "${CMAKE_CURRENT_SOURCE_DIR}/../docs/${page}.1.md")
    set(man_tmp "${CMAKE_CURRENT_BINARY_DIR}/${page}.1")
    set(man_gz "${CMAKE_CURRENT_BINARY_DIR}/${page}.1.gz")

    add_custom_command(
    OUTPUT "${man_gz}"
    COMMAND "${PANDOC_EXECUTABLE}" -f markdown-smart --standalone --to man "${src}" -o "${man_tmp}"
    COMMAND "${GZIP_EXECUTABLE}" -f "${man_tmp}"
    DEPENDS "${src}"
    COMMENT "Building man page ${page}.1.gz"
    VERBATIM
  )

    list(APPEND MAN1_OUTPUTS "${man_gz}")
endforeach()

# Attach the generated files to the default 'all' target
add_custom_target(manpages ALL DEPENDS ${MAN1_OUTPUTS})

# Install to $CMAKE_INSTALL_PREFIX/share/man/man1 (standard on Linux/openSUSE)
install(FILES ${MAN1_OUTPUTS} DESTINATION "${CMAKE_INSTALL_MANDIR}/man1")



# ------------------------------------------------------------------


# Install Compiled .mo Translation Files into correct target hierarchy
if(PO_FILES)
    foreach(po_file ${PO_FILES})
        get_filename_component(lang ${po_file} NAME_WE)
        install(FILES "${CMAKE_CURRENT_BINARY_DIR}/${lang}.mo"
                DESTINATION "share/locale/${lang}/LC_MESSAGES"
                RENAME "CMenu.mo")
    endforeach()
endif()

# System Level Shared Library Registration Setup
set(LD_CONF_FILE "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.conf")
file(WRITE "${LD_CONF_FILE}" "${CMAKE_INSTALL_FULL_LIBDIR}\n")

if(UNIX AND NOT APPLE)
    install(
    FILES "${LD_CONF_FILE}"
    DESTINATION "/etc/ld.so.conf.d"
    COMPONENT Runtime)
    install(
    CODE "
        if(NOT \"\$ENV{DESTDIR}\")
            execute_process(COMMAND ldconfig)
        endif()
    "
    COMPONENT Runtime)
endif()

# ==============================================================================
# Automation Target: Update Templates and Sync .po Files (make CMenu-pot)
# ==============================================================================
if(GETTEXT_FOUNDX)
    # Define explicitly tracked source file paths for scanning
    set(POT_SCAN_SRCS
        ${PROJECT_SOURCE_DIR}/menu.c
        ${PROJECT_SOURCE_DIR}/enterchr.c
        ${PROJECT_SOURCE_DIR}/enterstr.c
        ${PROJECT_SOURCE_DIR}/amort.c
        ${PROJECT_SOURCE_DIR}/iloan.c
        ${PROJECT_SOURCE_DIR}/lf.c
        ${PROJECT_SOURCE_DIR}/detach.c
        ${PROJECT_SOURCE_DIR}/stripansi.c
        ${PROJECT_SOURCE_DIR}/timer.c
        ${PROJECT_SOURCE_DIR}/whence.c
        ${COMMON_SRCS}
        exec.c futil.c scriou.c sig.c
        ui/ui_notcurses.c ui/ui_notcurses_display.c ui/ui_notcurses_input.c
        ui/ui_ncurses.c ui/ui_ncurses_display.c ui/ui_ncurses_input.c
        ui/ui_layout.c ui/ui_common.c
    )

    # Ensure the po directory exists in the source tree
    set(PO_DIR ${PROJECT_SOURCE_DIR}/po)
    file(MAKE_DIRECTORY ${PO_DIR})
    set(POT_FILE ${PO_DIR}/CMenu.pot)

    # Locate msgmerge if not already tracked by FindGettext
    if(NOT GETTEXT_MSGMERGE_EXECUTABLE)
        find_program(GETTEXT_MSGMERGE_EXECUTABLE msgmerge)
    endif()

    # Find all existing translation files in the po directory
    file(GLOB EXISTING_PO_FILES "${PO_DIR}/*.po")

    # 1. Base command: Extract translatable strings into the master template (.pot)
    set(POT_COMMANDS
        COMMAND xgettext
            -f "${PO_DIR}/POTFILES.in"
            --language=C
            --keyword=_
            --keyword=N_
            --keyword=gettext_noop
            --add-comments=TRANSLATORS:
            --package-name=CMenu
            --package-version=${PROJECT_VERSION}
            --output=${POT_FILE}
    )

    # 2. Append individual msgmerge updates for every .po file discovered
    if(GETTEXT_MSGMERGE_EXECUTABLE)
        foreach(po_file ${EXISTING_PO_FILES})
            get_filename_component(po_name ${po_file} NAME)
            list(APPEND POT_COMMANDS
                COMMAND ${GETTEXT_MSGMERGE_EXECUTABLE}
                    --update
                    --backup=none
                    "${po_file}"
                    "${POT_FILE}"
                COMMAND ${CMAKE_COMMAND} -E echo " -> Merged template updates into ${po_name}"
            )
        endforeach()
    endif()

    # Define the macro execution target hook
    add_custom_target(CMenu-pot
        ${POT_COMMANDS}
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Extracting strings to po/CMenu.pot and updating language catalogs..."
        VERBATIM
    )
endif()

# ==============================================================================
# Automation Target: Translate .po Files using Local Ollama (make CMenu-translate)
# ==============================================================================
# find_program(PYTHON_EXECUTABLE python3)

if(GETTEXT_FOUNDX AND PYTHON_EXECUTABLE)
    # Define target language pairings for your discovered .po files
    # For example, if you have po/de.po, map 'de' to 'German'
    set(LLM_COMMANDS)

    foreach(po_file ${EXISTING_PO_FILES})
        get_filename_component(lang ${po_file} NAME_WE)

        # Human-readable language inference helper for the LLM
        if(lang STREQUAL "de")
            set(lang_full "German")
            #       elseif(lang STREQUAL "es")
            #           set(lang_full "Spanish")
            #       elseif(lang STREQUAL "fr")
            #           set(lang_full "French")
            #       elseif(lang STREQUAL "ru")
            #           set(lang_full "Russian")
            #       elseif(lang STREQUAL "it")
            #           set(lang_full "Italian")
        else()
            set(lang_full ${lang}) # Fallback to code string
        endif()

        list(APPEND LLM_COMMANDS
            COMMAND ${PYTHON_EXECUTABLE} "${PROJECT_SOURCE_DIR}/translate_po.py" "${po_file}" "${lang_full}"
        )
    endforeach()

    if(LLM_COMMANDS)
        add_custom_target(CMenu-translate
            ${LLM_COMMANDS}
            DEPENDS CMenu-pot
            WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
            COMMENT "Invoking local Ollama instance to translate un-translated fields..."
            VERBATIM
        )
    endif()
endif()

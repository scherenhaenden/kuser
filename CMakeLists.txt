cmake_minimum_required(VERSION 3.16)
project(kuser VERSION 0.1 LANGUAGES CXX)

# ---- Options (porting toggles) ----
option(USE_KF6 "Build against KF6/Qt6 instead of KF5/Qt5" OFF)
option(ENABLE_LDAP "Build LDAP integration" OFF)               # OFF while porting; flip ON later
option(ENABLE_TRANSLATIONS "Install KI18n .po catalogs" OFF)   # OFF while porting; flip ON later

# ---- ECM & KDE basics ----
# Make sure 'extra-cmake-modules' (ECM) is installed on your system.
find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH
    ${ECM_MODULE_PATH}
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake
)

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

# Helpful summaries at the end
include(FeatureSummary)

# ---- Qt / KF selection ----
if (USE_KF6)
  set(QT_MIN 6.5)        # pick a sane minimum your distro has
  find_package(Qt6 ${QT_MIN} REQUIRED COMPONENTS Core Widgets Gui)
  find_package(KF6 REQUIRED COMPONENTS CoreAddons I18n WidgetsAddons)
  set(KFNS KF6)          # namespace prefix helper
  set(QTNS Qt6)
else()
  set(QT_MIN 5.15.2)
  find_package(Qt5 ${QT_MIN} REQUIRED COMPONENTS Core Widgets Gui)
  find_package(KF5 REQUIRED COMPONENTS CoreAddons I18n WidgetsAddons XmlGui Completion)
  set(KFNS KF5)
  set(QTNS Qt5)
endif()

# ---- Translations (KI18n) ----
# We always require KI18n for i18n API, but whether we install catalogs is optional.
# The macro we want is 'ki18n_install(po)' (not ecm_process_po_files).
# If you use Qt .ts/.qm flows, use 'ecm_install_po_files_as_qm' instead.
if (ENABLE_TRANSLATIONS)
  # po/ is the default KDE layout; adjust if yours differs.
  ki18n_install(po)
endif()

# ---- LDAP (KPimX Ldap) optional ----
set(HAVE_KPIM_LDAP 0)
if (ENABLE_LDAP)
  if (USE_KF6)
    # KF6 era
    find_package(KPim6Ldap QUIET)
    if (KPim6Ldap_FOUND)
      set(HAVE_KPIM_LDAP 1)
    endif()
  else()
    # KF5 era
    # Do NOT pin to a mismatched "5.115.0"; pick none or a broad minimum.
    find_package(KPim5Ldap QUIET)
    if (KPim5Ldap_FOUND)
      set(HAVE_KPIM_LDAP 1)
    endif()
  endif()
endif()

# ---- Sources ----
# Split your LDAP code, if possible, to keep conditionals tidy
set(KUSER_SOURCES
  ku_main.cpp
  ku_mainwidget.cpp
  ku_mainview.cpp
  ku_global.cpp
  ku_configdlg.cpp
  ku_user.cpp
  ku_group.cpp
  ku_usersystem.cpp
  ku_groupsystem.cpp
  ku_userfiles.cpp
  ku_groupfiles.cpp
  ku_misc.cpp
  ku_usermodel.cpp
  ku_groupmodel.cpp
  ku_adduser.cpp
  ku_edituser.cpp
  ku_deluser.cpp
  ku_addgroup.cpp
  ku_editgroup.cpp
  ku_delgroup.cpp
  ku_pwdlg.cpp
  ku_selectconn.cpp
  sid.cpp
  ku_prefs.cpp
)

if (HAVE_KPIM_LDAP)
  list(APPEND KUSER_SOURCES
    ku_userldap.cpp
    ku_groupldap.cpp
  )
endif()

add_executable(kuser ${KUSER_SOURCES})

# ---- Target properties ----
target_compile_features(kuser PRIVATE cxx_std_17)
if (MSVC)
  target_compile_options(kuser PRIVATE /permissive- /W4)
else()
  target_compile_options(kuser PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---- Link libraries ----
if (USE_KF6)
  target_link_libraries(kuser PRIVATE
    ${QTNS}::Core ${QTNS}::Gui ${QTNS}::Widgets
    ${KFNS}::CoreAddons ${KFNS}::I18n ${KFNS}::WidgetsAddons
  )
else()
  target_link_libraries(kuser PRIVATE
    ${QTNS}::Core ${QTNS}::Gui ${QTNS}::Widgets
    ${KFNS}::CoreAddons ${KFNS}::I18n ${KFNS}::WidgetsAddons ${KFNS}::XmlGui ${KFNS}::Completion
  )
endif()

if (HAVE_KPIM_LDAP)
  if (USE_KF6)
    target_link_libraries(kuser PRIVATE KPim6::Ldap)
  else()
    target_link_libraries(kuser PRIVATE KPim5::Ldap)
  endif()
  target_compile_definitions(kuser PRIVATE -DHAVE_KPIM_LDAP=1)
else()
  message(STATUS "KPim Ldap not found or disabled — building without LDAP support.")
endif()

# ---- Install ----
install(TARGETS kuser ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
# Install the UI description file
install(FILES kuserui.rc DESTINATION ${KDE_INSTALL_DATADIR}/kxmlgui5/kuser)

# Install the desktop file
install(FILES kuser.desktop DESTINATION ${KDE_INSTALL_APPDIR})

# Install the icon
install(FILES icon/kuser.png DESTINATION ${KDE_INSTALL_ICONDIR})


# ---- Feature summary ----
feature_summary(WHAT ALL INCLUDE_QUIET_PACKAGES FATAL_ON_MISSING_REQUIRED_PACKAGES)

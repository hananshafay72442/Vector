cmake_minimum_required(VERSION 3.21)

project(Vector VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick)

set(LIBSODIUM_ROOT "" CACHE PATH "libsodium installation directory")

find_path(LIBSODIUM_INCLUDE_DIR sodium.h
    PATHS "${LIBSODIUM_ROOT}/include"
    NO_DEFAULT_PATH
)

find_file(LIBSODIUM_STATIC_LIBRARY
    NAMES libsodium.a
    PATHS "${LIBSODIUM_ROOT}/lib"
    NO_DEFAULT_PATH
)

if(NOT LIBSODIUM_INCLUDE_DIR OR NOT LIBSODIUM_STATIC_LIBRARY)
    message(FATAL_ERROR "Could not find libsodium installation.")
endif()

add_library(libsodium::libsodium STATIC IMPORTED)

set_target_properties(libsodium::libsodium PROPERTIES
    IMPORTED_LOCATION "${LIBSODIUM_STATIC_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${LIBSODIUM_INCLUDE_DIR}"
)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appVector
    src/main.cpp
    src/features/authentication/domain/User.h
    src/features/authentication/domain/User.cpp
    src/features/authentication/application/IUserRepository.h
    src/features/authentication/application/IPasswordHasher.h
    src/features/authentication/application/AuthenticationService.h
    src/features/authentication/application/AuthenticationService.cpp
    src/features/authentication/infrastructure/persistence/JsonUserRepository.h
    src/features/authentication/infrastructure/persistence/JsonUserRepository.cpp
    src/features/authentication/infrastructure/security/Argon2idPasswordHasher.h
    src/features/authentication/infrastructure/security/Argon2idPasswordHasher.cpp
    src/features/dashboard/presentation/cpp/DashboardViewModel.h
    src/features/dashboard/presentation/cpp/DashboardViewModel.cpp
    src/features/satellites/domain/Satellite.h
    src/features/satellites/domain/SatelliteTree.h
    src/features/satellites/application/ISatelliteStorage.h
    src/features/satellites/infrastructure/persistence/JsonSatelliteStorage.h
    src/features/satellites/infrastructure/persistence/JsonSatelliteStorage.cpp
    src/features/satellites/application/SatelliteCatalog.h
    src/features/satellites/application/SatelliteCatalog.cpp
    src/features/satellites/presentation/cpp/SatelliteViewModel.h
    src/features/satellites/presentation/cpp/SatelliteViewModel.cpp
    src/core/data_structures/BinarySearchTree.h
    src/features/authentication/application/IRememberedSessionStore.h
    src/features/authentication/infrastructure/security/WindowsRememberedSessionStore.h
    src/features/authentication/infrastructure/security/WindowsRememberedSessionStore.cpp
    src/core/data_structures/Queue.h
    src/features/telemetry/domain/TelemetryAlert.h
    src/features/telemetry/application/TelemetryService.h
    src/features/telemetry/application/TelemetryService.cpp
    src/features/telemetry/presentation/cpp/TelemetryViewModel.h
    src/features/telemetry/presentation/cpp/TelemetryViewModel.cpp
    src/core/data_structures/Stack.h
    src/features/authentication/domain/UserEmailTree.h
    src/features/launcher/domain/Launch.h
    src/features/launcher/application/LaunchService.h
    src/features/launcher/application/LaunchService.cpp
    src/features/launcher/presentation/cpp/LaunchViewModel.h
    src/features/launcher/presentation/cpp/LaunchViewModel.cpp
)

qt_add_qml_module(appVector
    URI Vector
    VERSION 1.0
    QML_FILES
        src/ui/Main.qml
        src/ui/components/RippleButton.qml
        src/features/authentication/presentation/qml/LoginPage.qml
        src/features/authentication/presentation/qml/RegistrationPage.qml
        src/features/dashboard/presentation/qml/components/SummaryCard.qml
        src/features/dashboard/presentation/qml/DashboardPage.qml
        src/features/satellites/presentation/qml/SatellitePanel.qml
        src/features/telemetry/presentation/qml/TelemetryPage.qml
        src/features/launcher/presentation/qml/LauncherPage.qml
    SOURCES
        src/features/authentication/presentation/cpp/AuthViewModel.cpp
        src/features/authentication/presentation/cpp/AuthViewModel.h
)

set_target_properties(appVector PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appVector
    PRIVATE
        Qt6::Quick
        libsodium::libsodium
)

if(WIN32)
    target_link_libraries(appVector PRIVATE advapi32)
endif()

target_include_directories(appVector
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

include(GNUInstallDirs)
install(TARGETS appVector
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
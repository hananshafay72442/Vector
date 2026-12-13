#include <QCoreApplication>
#include <QDebug>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QVariant>

#include <exception>

#include "features/authentication/application/AuthenticationService.h"
#include "features/authentication/infrastructure/persistence/JsonUserRepository.h"
#include "features/authentication/infrastructure/security/Argon2idPasswordHasher.h"
#include "features/authentication/infrastructure/security/WindowsRememberedSessionStore.h"
#include "features/authentication/presentation/cpp/AuthViewModel.h"
#include "features/dashboard/presentation/cpp/DashboardViewModel.h"
#include "features/launcher/application/LaunchService.h"
#include "features/launcher/presentation/cpp/LaunchViewModel.h"
#include "features/satellites/infrastructure/persistence/JsonSatelliteStorage.h"
#include "features/satellites/presentation/cpp/SatelliteViewModel.h"
#include "features/telemetry/application/TelemetryService.h"
#include "features/telemetry/presentation/cpp/TelemetryViewModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName("Vector");
    QCoreApplication::setApplicationName("Vector");

    try
    {
        satellite::authentication::JsonUserRepository userRepository;
        satellite::authentication::Argon2idPasswordHasher passwordHasher;
        satellite::authentication::WindowsRememberedSessionStore rememberedSessionStore;

        satellite::authentication::AuthenticationService authenticationService(
            userRepository,
            passwordHasher,
            rememberedSessionStore
        );
        satellite::authentication::AuthViewModel authViewModel(authenticationService);
        satellite::dashboard::DashboardViewModel dashboardViewModel;

        satellite::satellites::JsonSatelliteStorage satelliteStorage;
        satellite::satellites::SatelliteCatalog satelliteCatalog(satelliteStorage);
        satellite::satellites::SatelliteViewModel satelliteModel(satelliteCatalog);

        satellite::telemetry::TelemetryService telemetryService(satelliteCatalog);
        satellite::telemetry::TelemetryViewModel telemetryModel(telemetryService);

        satellite::launcher::LaunchService launchService(satelliteCatalog);
        satellite::launcher::LaunchViewModel launchModel(launchService);

        QObject::connect(
            &launchModel,
            &satellite::launcher::LaunchViewModel::catalogChanged,
            &satelliteModel,
            &satellite::satellites::SatelliteViewModel::catalogChanged
        );

        QObject::connect(
            &authViewModel,
            &satellite::authentication::AuthViewModel::loggedOut,
            &launchModel,
            &satellite::launcher::LaunchViewModel::pause
        );

        const auto refreshDashboard = [&dashboardViewModel, &satelliteCatalog, &telemetryModel]()
        {
            dashboardViewModel.setCounts(
                satelliteCatalog.totalSatellites(),
                satelliteCatalog.activeSatellites(),
                telemetryModel.pendingAlertCount()
            );
        };

        refreshDashboard();

        QObject::connect(
            &satelliteModel,
            &satellite::satellites::SatelliteViewModel::catalogChanged,
            &dashboardViewModel,
            refreshDashboard
        );

        QObject::connect(
            &telemetryModel,
            &satellite::telemetry::TelemetryViewModel::alertsChanged,
            &dashboardViewModel,
            refreshDashboard
        );

        QObject::connect(
            &satelliteModel,
            &satellite::satellites::SatelliteViewModel::catalogChanged,
            &telemetryModel,
            &satellite::telemetry::TelemetryViewModel::refreshReadings
        );

        QQmlApplicationEngine engine;

        engine.setInitialProperties({
            {"auth", QVariant::fromValue(static_cast<QObject *>(&authViewModel))},
            {"dashboardModel", QVariant::fromValue(static_cast<QObject *>(&dashboardViewModel))},
            {"satelliteModel", QVariant::fromValue(static_cast<QObject *>(&satelliteModel))},
            {"telemetryModel", QVariant::fromValue(static_cast<QObject *>(&telemetryModel))},
            {"launchModel", QVariant::fromValue(static_cast<QObject *>(&launchModel))}
        });

        QObject::connect(
            &engine,
            &QQmlApplicationEngine::objectCreationFailed,
            &app,
            []()
            {
                QCoreApplication::exit(-1);
            },
            Qt::QueuedConnection
        );

        engine.loadFromModule("Vector", "Main");

        if (engine.rootObjects().isEmpty())
            return -1;

        authViewModel.restoreSession();
        return app.exec();
    }
    catch (const std::exception &error)
    {
        qCritical() << "Application initialization failed:" << error.what();
        return -1;
    }
}
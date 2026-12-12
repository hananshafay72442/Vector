#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QCoreApplication>
#include <QVariant>
#include <QDebug>

#include <exception>

#include "features/authentication/infrastructure/persistence/JsonUserRepository.h"
#include "features/authentication/infrastructure/security/Argon2idPasswordHasher.h"
#include "features/authentication/application/AuthenticationService.h"
#include "features/authentication/presentation/cpp/AuthViewModel.h"
#include "features/dashboard/presentation/cpp/DashboardViewModel.h"
#include "features/authentication/infrastructure/security/WindowsRememberedSessionStore.h"
#include "features/satellites/infrastructure/persistence/JsonSatelliteStorage.h"
#include "features/satellites/presentation/cpp/SatelliteViewModel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName("Vector");
    QCoreApplication::setApplicationName("Vector");

    try
    {
        // Create infrastructure dependencies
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

        dashboardViewModel.setCounts(
            satelliteCatalog.totalSatellites(),
            satelliteCatalog.activeSatellites(),
            dashboardViewModel.pendingAlerts()
        );

        QObject::connect(
            &satelliteModel,
            &satellite::satellites::SatelliteViewModel::satelliteAdded,
            &dashboardViewModel,
            [&dashboardViewModel, &satelliteCatalog](bool)
            {
                dashboardViewModel.setCounts(
                    satelliteCatalog.totalSatellites(),
                    satelliteCatalog.activeSatellites(),
                    dashboardViewModel.pendingAlerts()
                );
            }
        );

        QQmlApplicationEngine engine;

        engine.setInitialProperties({
            {"auth", QVariant::fromValue(static_cast<QObject *>(&authViewModel))},
            {"dashboardModel", QVariant::fromValue(static_cast<QObject *>(&dashboardViewModel))},
            {"satelliteModel", QVariant::fromValue(static_cast<QObject *>(&satelliteModel))}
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

        engine.loadFromModule(
            "Vector",
            "Main");

        if (engine.rootObjects().isEmpty())
            return -1;

        authViewModel.restoreSession();
        return app.exec();
    }
    catch (const std::exception &error)
    {
        qCritical() << "Application initialization failed:"
                    << error.what();

        return -1;
    }
}
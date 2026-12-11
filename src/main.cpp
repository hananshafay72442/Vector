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

        // Create application service
        satellite::authentication::AuthenticationService authenticationService(
            userRepository,
            passwordHasher);

        // Create presentation layer
        satellite::authentication::AuthViewModel authViewModel(
            authenticationService);

        satellite::dashboard::DashboardViewModel dashboardViewModel;

        satellite::authentication::WindowsRememberedSessionStore rememberedSessionStore;

        satellite::authentication::AuthenticationService authenticationService(
            userRepository,
            passwordHasher,
            rememberedSessionStore
        );

        QQmlApplicationEngine engine;

        engine.setInitialProperties({
            {"auth", QVariant::fromValue(static_cast<QObject *>(&authViewModel))},
            {"dashboardModel", QVariant::fromValue(static_cast<QObject *>(&dashboardViewModel))}
        });

        QObject::connect(
            &engine,
            &QQmlApplicationEngine::objectCreationFailed,
            &app,
            []()
            {
                QCoreApplication::exit(-1);
            },
            Qt::QueuedConnection);

        engine.loadFromModule(
            "Vector",
            "Main");

        if (engine.rootObjects().isEmpty())
            return -1;

        authViewModel.restoreSession();
        return app.exec();

        return app.exec();
    }
    catch (const std::exception &error)
    {
        qCritical() << "Application initialization failed:"
                    << error.what();

        return -1;
    }
}
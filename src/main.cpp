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

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName("SatelliteManagementSystem");
    QCoreApplication::setApplicationName("SatelliteManagementSystem");


    try
        {
            // Create infrastructure dependencies
            satellite::authentication::JsonUserRepository userRepository;
            satellite::authentication::Argon2idPasswordHasher passwordHasher;

            // Create application service
            satellite::authentication::AuthenticationService authenticationService(
                userRepository,
                passwordHasher
            );

            // Create presentation layer
            satellite::authentication::AuthViewModel authViewModel(
                authenticationService
            );

            // Create QML engine
            QQmlApplicationEngine engine;

            // Expose AuthViewModel to the root QML component
            engine.setInitialProperties({
                {
                    "auth",
                    QVariant::fromValue(
                        static_cast<QObject*>(&authViewModel)
                    )
                }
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
                "SatelliteManagementSystem",
                "Main"
            );

            if (engine.rootObjects().isEmpty())
                    return -1;

                return app.exec();
            }
            catch (const std::exception& error)
            {
                qCritical() << "Application initialization failed:"
                            << error.what();

                return -1;
            }
        }
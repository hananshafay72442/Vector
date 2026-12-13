#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include <QVariantList>
#include <QVariantMap>

#include "../../application/LaunchService.h"

namespace satellite::launcher
{
class LaunchViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QVariantList queue READ queue NOTIFY queueChanged)
    Q_PROPERTY(QVariantList history READ history NOTIFY historyChanged)
    Q_PROPERTY(QVariantMap flight READ flight NOTIFY flightChanged)
    Q_PROPERTY(int countdown READ countdown NOTIFY progressChanged)
    Q_PROPERTY(qreal motion READ motion NOTIFY progressChanged)

public:
    explicit LaunchViewModel(LaunchService &service, QObject *parent = nullptr);

    QVariantList queue() const;
    QVariantList history() const;
    QVariantMap flight() const;
    int countdown() const;
    qreal motion() const;

    Q_INVOKABLE QString schedule(const QString &name, int orbit, int priority);
    Q_INVOKABLE void prioritize(int id);
    Q_INVOKABLE void cancel(int id);
    Q_INVOKABLE void start();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void resume();
    Q_INVOKABLE void abort();

signals:
    void queueChanged();
    void historyChanged();
    void flightChanged();
    void progressChanged();
    void catalogChanged();

private:
    QString status(LaunchOutcome outcome) const;
    QString detail(LaunchOutcome outcome, const QString &catalogId) const;
    QVariantMap requestMap(const LaunchRequest &request) const;
    void tick();

    LaunchService &m_service;
    QTimer m_timer;
    QElapsedTimer m_elapsed;
};
}
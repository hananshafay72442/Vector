#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include "../../../../core/data_structures/Stack.h"
#include "../../application/SatelliteCatalog.h"

namespace satellite::satellites
{
class SatelliteViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList satellites READ satellites NOTIFY catalogChanged)
    Q_PROPERTY(bool canUndoEdit READ canUndoEdit NOTIFY catalogChanged)

public:
    explicit SatelliteViewModel(SatelliteCatalog &catalog, QObject *parent = nullptr);

    QVariantList satellites() const;
    bool canUndoEdit() const;

    Q_INVOKABLE QVariantMap addSatellite(
        const QString &name,
        const QString &launchDate,
        const QString &orbitType,
        bool active,
        const QString &lastChargedOn
    );

    Q_INVOKABLE QVariantMap findById(const QString &catalogId) const;

    Q_INVOKABLE QString updateSatellite(
        const QString &catalogId,
        const QString &name,
        const QString &launchDate,
        const QString &orbitType,
        bool active,
        const QString &lastChargedOn
    );

    Q_INVOKABLE QVariantMap undoLastEdit();

    Q_INVOKABLE QString deleteSatellite(const QString &catalogId);

signals:
    void catalogChanged();

private:
    void discardDeletedEdits();

    SatelliteCatalog &m_catalog;
    Stack<Satellite> m_editHistory;
};
}
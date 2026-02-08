#pragma once

#include <QList>
#include <QString>

struct CountryInfoItem
{
    QString name;
    QString code;
    QList<int> operatorInfoItemIndexes;
};

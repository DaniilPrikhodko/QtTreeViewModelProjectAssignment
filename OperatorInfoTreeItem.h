#pragma once

#include <QList>
#include <QString>

#include "BaseTreeItem.h"
#include "OperatorInfoItem.h"

class OperatorInfoTreeItem : public BaseTreeItem
{
public:
    OperatorInfoTreeItem(OperatorInfoItem &infoItem)
        : BaseTreeItem(Operator)
        , infoItem{std::move(infoItem)}
    {}

    int getChildIndex(int row) const override { return -1; }

    ViewData getData() const override
    {
        return { "Operators/" + QString::number(infoItem.mcc) + '_' + QString::number(infoItem.mnc) + ".png",
                infoItem.name + " (" + QString::number(infoItem.mcc) + '-' + QString::number(infoItem.mnc) + ')',
                QFont("Arial", 10, 500)};
    }

    OperatorInfoItem infoItem;
};

#include "TreeModel.h"

#include <QIcon>

TreeModel::TreeModel(QObject *parent)
    : root(BaseTreeItem::Root), QAbstractItemModel{ parent }
{}

QModelIndex TreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return {};

    if (parent.isValid())
    {
        BaseTreeItem* parentItem = static_cast<BaseTreeItem*>(parent.internalPointer());
        int childIndex = parentItem->getChildIndex(row);

        switch (parentItem->type)
        {
        case BaseTreeItem::Root:
            return createIndex(row, column, &countryInfoItems[childIndex]);
        case BaseTreeItem::Country:
            return createIndex(row, column, &operatorInfoItems[childIndex]);
        case BaseTreeItem::Operator:
            return {};
        }
    }
    else
    {
        return createIndex(row, column, &countryInfoItems[row]);
    }

    return {};
}

QModelIndex TreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return {};

    BaseTreeItem* item = static_cast<BaseTreeItem*>(index.internalPointer());
    int parentIndex = item->getParentIndex();

    switch(item->type)
    {
    case BaseTreeItem::Operator:
        return createIndex(countryInfoItems[parentIndex].getRow(), 0, &countryInfoItems[parentIndex]);
    case BaseTreeItem::Country:
    case BaseTreeItem::Root:
        return {};
    }

    return {};
}

int TreeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        auto item = static_cast<const BaseTreeItem*>(parent.constInternalPointer());
        return item->getChildCount();
    }

    return root.getChildCount();
}

int TreeModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 1;
}

QVariant TreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return {};

    auto item = static_cast<const BaseTreeItem*>(index.internalPointer());
    ViewData data = item->getData();

    switch (role) {
    case Icon: return QIcon(data.logoFilePath);
    case Text: return data.displayText;
    case Font: return data.font;
    default:
        return QVariant();
    }
}

void TreeModel::setData(QList<OperatorInfoItem>& operatorsInfoData, QList<CountryInfoItem>& countriesInfoData)
{
    beginResetModel();

    operatorInfoItems.reserve(operatorsInfoData.size());
    for (OperatorInfoItem &item : operatorsInfoData)
        operatorInfoItems.push_back({item});

    countryInfoItems.reserve(countriesInfoData.size());
    for (int countryInfoIndex = 0; countryInfoIndex < countriesInfoData.size(); ++countryInfoIndex)
    {
        countryInfoItems.push_back({countriesInfoData[countryInfoIndex], -1, countryInfoIndex});
        CountryInfoTreeItem& lastAddedItem = countryInfoItems.last();

        for (int localRowIndex = 0; int operatorInfoIndex: std::as_const(lastAddedItem.infoItem.operatorInfoItemIndexes))
        {
            operatorInfoItems[operatorInfoIndex].setParentIndex(countryInfoItems.size() - 1);
            operatorInfoItems[operatorInfoIndex].setRow(localRowIndex++);
        }
    }

    root.setChildCount(countryInfoItems.size());

    endResetModel();
}
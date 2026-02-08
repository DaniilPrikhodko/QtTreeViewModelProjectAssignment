#pragma once

#include <QAbstractItemModel>
#include <QFont>

#include "CountryInfoTreeItem.h"
#include "OperatorInfoTreeItem.h"

class TreeModel: public QAbstractItemModel
{
    Q_OBJECT

    enum ViewRoles
    {
        Icon = Qt::DecorationRole,
        Text = Qt::DisplayRole,
        Font = Qt::FontRole
    };

public:
    Q_DISABLE_COPY_MOVE(TreeModel)

    explicit TreeModel(QObject* parent = nullptr);

    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex{}) const override;

    QModelIndex parent(const QModelIndex& index) const override;

    int rowCount(const QModelIndex& parent = QModelIndex{}) const override;

    int columnCount(const QModelIndex& parent = QModelIndex{}) const override;

    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

    void setData(QList<OperatorInfoItem>& operatorsInfoData, QList<CountryInfoItem>& countriesInfoData); //Convert data to tree items

private:
    BaseTreeItem root;
    QList<CountryInfoTreeItem> countryInfoItems;
    QList<OperatorInfoTreeItem> operatorInfoItems;
};

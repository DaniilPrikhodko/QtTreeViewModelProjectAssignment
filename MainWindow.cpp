#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QSqlResult>
#include <QHash>

#include <algorithm>

#include "MainWindow.h"
#include "./ui_MainWindow.h"

MainWindow::MainWindow() : ui(new Ui::MainWindow), model(this)
{
    ui->setupUi(this);

    auto [operatorInfoItems, countryInfoItems] = getDbData();
    model.setData(operatorInfoItems, countryInfoItems);
    ui->treeView->setModel(&model);
}

QPair<QList<OperatorInfoItem>,QList<CountryInfoItem>> MainWindow::getDbData() const {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setHostName("localhost");
    db.setDatabaseName("system.db");
    db.open();

    auto operatorInfoItems = getOperatorInfoItems(db);
    auto countriesInfo = getCountriesInfo(db, operatorInfoItems);

    db.close();

    return { operatorInfoItems, countriesInfo };
}

QList<OperatorInfoItem> MainWindow::getOperatorInfoItems(const QSqlDatabase& db) const
{
    QSqlQuery query("SELECT count(*) FROM operators", db);
    query.next();
    int operatorsNum = query.value(0).toInt();

    QList<OperatorInfoItem> operatorInfoItems;
    operatorInfoItems.reserve(operatorsNum);

    query.exec("SELECT name, mcc, mnc FROM operators ORDER BY mcc");

    while (query.next())
        operatorInfoItems.push_back({query.value(0).toString(), query.value(1).toInt(), query.value(2).toInt()});

    return operatorInfoItems;
}

QList<CountryInfoItem> MainWindow::getCountriesInfo(const QSqlDatabase& db, const QList<OperatorInfoItem>& operatorInfoItems) const
{
    QSqlQuery query("SELECT count(*) FROM countries", db);
    query.next();
    int countriesNum = query.value(0).toInt();

    QList<CountryInfoItem> countryInfoItems;
    countryInfoItems.reserve(countriesNum);

    query.exec("SELECT name, code, mcc FROM countries ORDER BY code");

    while (query.next())
    {
        const QString countryName = query.value(0).toString();
        const QString countryCode = query.value(1).toString();
        int mcc = query.value(2).toInt();

        auto [operInfoItemsRangeStart, operInfoItemsRangeEnd] = std::equal_range(operatorInfoItems.cbegin(), operatorInfoItems.cend(),
                                               OperatorInfoItem("", mcc, 0),
                                               [](const OperatorInfoItem &lhs, const OperatorInfoItem &rhs)
                                               { return lhs.mcc < rhs.mcc; });

        QList<int> operInfoIndexList;
        if (operInfoItemsRangeStart != operatorInfoItems.cend() && operInfoItemsRangeStart->mcc == mcc)
        {
            operInfoIndexList.resize(operInfoItemsRangeEnd - operInfoItemsRangeStart);
            std::iota(operInfoIndexList.begin(), operInfoIndexList.end(),
                      std::distance(operatorInfoItems.cbegin(), operInfoItemsRangeStart));
        }

        if (!countryInfoItems.isEmpty() && countryCode == countryInfoItems.last().code)
        {
            if (!operInfoIndexList.isEmpty())
                countryInfoItems.last().operatorInfoItemIndexes.append(operInfoIndexList.cbegin(),operInfoIndexList.cend());
        }
        else
            countryInfoItems.push_back({countryName, countryCode, operInfoIndexList});
    }

    countryInfoItems.shrink_to_fit();

    return countryInfoItems;
}

MainWindow::~MainWindow()
{
    delete ui;
}
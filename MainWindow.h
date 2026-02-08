#pragma once

#include <QMainWindow>
#include <QSqlDatabase>

#include "TreeModel.h"

namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow();
    ~MainWindow();

private:
    QPair<QList<OperatorInfoItem>,QList<CountryInfoItem>> getDbData() const;
    QList<OperatorInfoItem> getOperatorInfoItems(const QSqlDatabase& db) const;
    QList<CountryInfoItem> getCountriesInfo(const QSqlDatabase& db, const QList<OperatorInfoItem>& operatorInfoItems) const;

    TreeModel model;

    Ui::MainWindow *ui;
};

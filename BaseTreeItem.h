#pragma once

#include <QString>
#include <QFont>

struct ViewData
{
    QString logoFilePath;
    QString displayText;
    QFont font;
};

class BaseTreeItem
{
public:
    enum TreeItemType: char
    {
        Root,
        Country,
        Operator
    } type;

    BaseTreeItem(TreeItemType type, int parentIndex = -1, int row = 0, int childCount = 0)
        : type{type}
        , parentIndex{parentIndex}
        , row{row}
        , childCount{childCount}
    {}

    void setParentIndex(int index) { parentIndex = index; }

    int getParentIndex() { return parentIndex; }

    void setRow(int row) { this->row = row; }

    int getRow() const { return row; }

    void setChildCount(int count) { childCount = count; }

    int getChildCount() const { return childCount; }

    virtual ViewData getData() const { return {}; }

    virtual int getChildIndex(int row) const { return row; }

private:
    int parentIndex{-1};
    int row{0};
    int childCount{0};
};

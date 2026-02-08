#pragma once

#include "BaseTreeItem.h"
#include "CountryInfoItem.h"

class CountryInfoTreeItem : public BaseTreeItem
{
public:
    CountryInfoTreeItem(CountryInfoItem &infoItem, int parentIndex, int row)
        : BaseTreeItem(Country, parentIndex, row, infoItem.operatorInfoItemIndexes.size())
        , infoItem{std::move(infoItem)}
    {}

    virtual int getChildIndex(int row) const override
    {
        return infoItem.operatorInfoItemIndexes[row];
    }

    virtual ViewData getData() const override
    {
        return { "Countries/" + infoItem.code + ".png",
                infoItem.name,
                QFont("Arial", 10, 800)};
    }

    CountryInfoItem infoItem;
};

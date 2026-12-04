#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <vector>

enum class OderType
{
    GoodTillCanecl,
    FillAndKill
};

enum class OrderSide
{
    Buy,
    Sell
};

using Price = std::int32_t;
using Quantity = std::uint32_t;
using OrderId = std::uint64_t;

//think of levels when making order book
// made up of price and quantity

struct LevelInfo
{
    Price price_;
    Quantity quantity_;
};
using LevelInfos = std::vector<LevelInfo>;

class OrderbookLevelInfos
{
public:
//public API's
    OrderbookLevelInfos(const LevelInfos& bids, const LevelInfos& asks)
        : bids_{bids}
        , asks_{asks}   
    { }
    
    const LevelInfos& GetBids() const { return bids_; }
    const LevelInfos& GetAsks() const { return asks_; }

//Private API's
private:
    LevelInfos bids_;
    LevelInfos asks_;
};
//describe what we will be adding to the order book 

class Order 
{
public:
    Order(OrderType, orderType, OrderID orderId, Side side type, OrderSide side, Price pricem Quantity quantity_
        :orderType_{ orderType }
        , orderId_{ orderId }
        , side_{ side }
        , price_{ price }
        , quantity_{ quantity }
        , initialQuantity_{ quantity }
        , remainingQuantity_{ quantity }
    { }
    OrderId GetOrderId() const { return orderId_; }
    OrderSide GetSide() const { return side_; }
    Price GetPrice() const { return price_; }
    Quantity GetQuantity() const { return quantity_; }
    Quantity GetInitialQuantity() const { return initialQuantity_; }
    Quantity GetRemainingQuantity() const { return remainingQuantity_; }
    Quantity GetFilledQuantity() const { return initialQuantity_ - remainingQuantity_; }
/*When a trade happens the lowest quantity between both orders is used to fill both orders because you cant overfill an order */
    void Fill(Quantity quantity)
    {
        if (quantity > remainingQuantity_)
        {
            throw std::runtime_error("Cannot fill more than remaining quantity");
        }
        remainingQuantity_ -= quantity;
    }



private:
    OrderType orderType_;
    OrderId orderId_;
    OrderSide side_;
    Price price_;
    Quantity quantity_;
    Quantity initialQuantity_;
    Quantity remainingQuantity_;
};

using OrderPointer = std::shared_ptr<Order>;
using OrderPointers = std::list<OrderPointer>;

 class OrderModify
 {
public:
    OrderModify(OrderId orderId, Side sidee, Price price, Quantity quantitiy)
        : orderId_{ orderId }
        , price_{ price }
        , quantity_{ quantity }
    { }

    OrderId GetOrderId() const { return orderId_; }
    Price GetNewPrice() const { return price_; }
    Side GetSide() const { return side ; }
    Quantity GetNewQuantity() const { return quantity_; }

    OrderPointer ToOrderPointer(OrderType type) const
    {
        return std::make_shared<Order>(type, GetOrderId(), GetSide(), GetNewPrice(), GetNewQuantity());
    }
private:
    OrderId orderId_;
    Price price_;
    Side side_;
    Quantity quantity_;
};

struct TradeInfo
{
    OrderId orderId_;
    Price price_;
    Quantity quantity_;
};

class Trade
{
public:
    Trade(const TradeInfo& bidTrade, cost TradeInfo& askTrade) 
        : bidTrade_{ bidTrade }
        , askTrade_{ askTrade }
    { }

    const TradeInfo& GetBidTrade() const { return bidTrade_; }
    const TradeInfo& GetAskTrade() const { return askTrade_; }
private:
    TradeInfo bidTrade_;
    TradeInfo askTrade_;
};

using Trades = std::vector<Trade>;

class Orderbook
{
private:
    struct OrderEntry
    {
        OrderPointer order_{ nullptr };
        OrderPointers::location_;
    };
    std::map<Price, OrderPointers, std::greater<Price>> bids_;
    std::map<Price, OrderPointers, std::less<Price>> asks_;
    std::unordered_map<OrderId, OrderEntry> orders_;

    bool CanMatch(Side side, Price price) const
    {
        if (side == OrderSide::Buy)
        {
            if (asks_.empty())
            {
                return false;
            const auto& bestAsk = asks_.begin
            return price >= bestAsk;

            }
            else
            {
                if (bids_.empty())
                {
                    return false;
                }
                const auto& bestBid = bids_.begin()->first;
                return price <= bestBid;
            }
    }
};

int main()
{
    return 0;
}

}
int main()
{
    return 0;
}
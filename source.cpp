#include <iostream>
#include "queue.h"
#include "order.h"
#include <map>

class Stock{
private:
 std::string ticker;
 std::map<int, Queue> buyMap;
 std::map<int, Queue> sellMap;
 SN* orderHistory;
 long price;
 //map (for O(logn) max and min) of Qs (for time priority)
 //works because only time you use time priority is in tie cases
 // one for bids, one for asks
 // add "getLatestPrice()" that returns latest price attribute, negative if
 // no trades yet
 // matching engine executes on every submitted bid or ask
 // no need for any extra checks, very greedy in that sense. If there is an 
 // existing buy "revealed" to match with an existing ask, they would've
 // matched already when either one submitted
public:
 long getPrice() const;
 int insertBuyOrder(Order);
 int insertSellOrder(Order);
};

long Stock::getPrice() const { return price; }

int Stock::insertBuyOrder(long price, long quantity)
{
 if (price > 0 && quantity > 0)
 {
  Order o{OrderType::Buy, price, quantity};
  if (sellMap.contains()
 }
 return 0;
}
int main()
{
 Order o(OrderType::Buy,105,1000);
}

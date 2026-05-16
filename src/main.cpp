#include <iostream>
#include "queue.h"
#include "order.h"
#include <map>
#include "stock.h"
#include <random>


/* generate random positive int in given range
learncpp.com 8.14 */

int randomPositive(int min, int max)
{
 static std::random_device rd; // seeding
 static std::mt19937 gen(rd()); // generating marsenne twister

 //both above are one time computations per program, which is why static
 std::uniform_int_distribution<int> dist(min, max);
 return dist(gen);
}


/* function that asks the user if they want to input an order
   and returns yes or no */

int askForInput()
{
 std::cout << "Would you like to input an order? (Y/N)\n";
 std::string a;
 std::cin >> a;

 while (a != "Y" && a != "N")
 {
  std::cin.clear(); 
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Not right! Try again!\n";
  std::cin >> a;
 }

 if (a == "N") { std::cout << "Ok goodbye.\n"; return 0; }
 return 1;
}


/* Func that asks for an order and returns it */

Order askForOrder()
{
 std::cout << "Enter an orderType (0 for buy, 1 for sell): ";
 int input;
 std::cin >> input;

 while (input != 0 && input != 1)
 {
  std::cin.clear(); 
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Not right! Try again!\n";
  std::cin >> input;
 }
 OrderType oT;
 if (input) { oT = OrderType::Sell; } else { oT = OrderType::Buy; }

 std::cout << "Enter a quantity of shares: ";
 long inputQ;
 std::cin >> inputQ;

 while (!(inputQ > 0))
 {
  std::cin.clear(); 
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Not right! Try again!\n";
  std::cin >> inputQ;
 }
 long quant = inputQ;

 std::cout << "Enter a price per share (in cents): ";
 long inputP;
 std::cin >> inputP;

 while (!(inputP > 0))
 {
  std::cin.clear(); 
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Not right! Try again!\n";
  std::cin >> inputP;
 }
 long price = inputP;
 
 Order o = Order(oT, quant, price);
 return o; 
}


/* Func to make default stocks with random values given a ticker.
   Used to start with something */

Stock makeDefaultStock(const std::string& ticker)
{ 
 Stock s(ticker);

 Order o(OrderType::Buy,randomPositive(10,120),randomPositive(10000, 20000));
 Order o2(OrderType::Sell,randomPositive(10,120),randomPositive(10000, 20000));
 Order o3(OrderType::Buy, randomPositive(10,120),randomPositive(10000, 20000)); 
 Order o4(OrderType::Sell, randomPositive(10,120),randomPositive(10000, 20000));

 s.BuyOrder(o);
 s.SellOrder(o2);
 s.BuyOrder(o3);
 s.SellOrder(o4);

 return s;
}


/* gets user input for ticker and returns it, ticker must be in market */

std::string askForTicker(const std::map<std::string, Stock>& market)
{
 std::cout << "Which stock would you like to make an order for? ";
 std::string t;
 std::cin >> t;

 while (!(market.count(t)))
 {
  std::cin.clear(); 
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  std::cout << "Not right! Try again!\n";
  std::cin >> t;
 }

 return t;
}


/* prints the market */

void printMarket(const std::map<std::string, Stock>& market)
{
 std::cout << "------------------\n";
 for (const std::pair<const std::string, Stock>& stock : market) 
 { 
  std::cout << "\n"; 
  stock.second.printStock();
 }
 std::cout << "------------------\n";
}


int main()
{
 std::map<std::string, Stock> market;
 market.emplace("SPY", makeDefaultStock("SPY"));
// market.emplace("NFLX", makeDefaultStock("NFLX"));
// market.emplace("MSFT", makeDefaultStock("MSFT"));
 market.emplace("VT", makeDefaultStock("VT"));
 printMarket(market);

 while (askForInput())
 {
  std::string ticker = askForTicker(market);
  Order o = askForOrder();
  std::map<std::string, Stock>::iterator it = market.find(ticker); 
  if (o.getOType() == OrderType::Sell) { it->second.SellOrder(o); }
  else { it->second.BuyOrder(o); }
  
  std::cout << "Here is the updated market:\n";
  printMarket(market);  
 }

 std::cout << "Thank you for testing!\n";
}

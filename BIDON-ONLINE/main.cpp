#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

class Date {
int day,month,year;
public:
Date(int d=1,int m=1,int y=2026):day(d),month(m),year(y){}
string toString(){return to_string(day)+"/"+to_string(month)+"/"+to_string(year);}
int serial() const {return year*365+month*30+day;}
int operator-(Date other){return serial()-other.serial();}
Date addDays(int x){return Date(day+x,month,year);}
};

class Bid{public:int bidderID; double amount; Date date; Bid(int i,double a,Date d):bidderID(i),amount(a),date(d){} };

class User{
int id; string name,phone;
public:
User(int i=0,string n="",string p=""):id(i),name(n),phone(p){}
int getID(){return id;} string getName(){return name;}
};

class Item{
string id,name; int sellerID; double startPrice; bool open; Date endDate; vector<Bid> bids;
public:
Item(string i="",string n="",int s=0,double p=0,Date e=Date()):id(i),name(n),sellerID(s),startPrice(p),open(true),endDate(e){}
string getID(){return id;} bool isOpen(){return open;} string getName(){return name;}
double highestBid(){double m=startPrice; for(auto &b:bids) if(b.amount>m) m=b.amount; return m;}
void placeBid(int uid,double amt,Date d){ if(!open){cout<<"Auction closed\n"; return;} if(amt<highestBid()+10){cout<<"Minimum increment is 10\n"; return;} bids.push_back(Bid(uid,amt,d)); cout<<"Bid accepted\n"; }
void close(){open=false;}
void autoClose(Date now){ if((now-endDate)>=0) open=false; }
void winner(){double m=startPrice; int w=-1; for(auto &b:bids) if(b.amount>m){m=b.amount; w=b.bidderID;} if(w==-1) cout<<"No bids\n"; else cout<<"Winner User ID: "<<w<<" Amount: "<<m<<endl; }
void history(){for(auto &b:bids) cout<<"User "<<b.bidderID<<" -> "<<b.amount<<endl;}
string csv(){return id+","+name+","+to_string(sellerID)+","+to_string(startPrice)+","+(open?"1":"0");}
};

class AuctionSystem{
vector<User> users; vector<Item> items;
public:
void addUser(User u){users.push_back(u);}
void addItem(Item i){items.push_back(i);}
User* findUser(int id){for(auto &u:users) if(u.getID()==id) return &u; return nullptr;}
Item* findItem(string id){for(auto &i:items) if(i.getID()==id) return &i; return nullptr;}
void bid(int uid,string iid,double amt){ if(!findUser(uid)){cout<<"User not found\n"; return;} Item* x=findItem(iid); if(!x){cout<<"Item not found\n"; return;} x->placeBid(uid,amt,Date(1,5,2026)); }
void closeAuction(string iid){Item* x=findItem(iid); if(x){x->close(); x->winner();}}
void showHistory(string iid){Item* x=findItem(iid); if(x) x->history();}
void report(){for(auto &i:items) cout<<i.getID()<<" - "<<i.getName()<<" Highest: "<<i.highestBid()<<endl;}
void save(){ofstream f("items.csv"); for(auto &i:items) f<<i.csv()<<endl; f.close();}
};

int main(){
AuctionSystem s; int ch;
do{
cout<<"\n1.Register User\n2.Add Item\n3.Place Bid\n4.Close Auction\n5.View Bid History\n6.Report\n7.Save\n8.Exit\nChoice: "; cin>>ch;
if(ch==1){int id; string n,p; cout<<"ID Name Phone: "; cin>>id>>n>>p; s.addUser(User(id,n,p));}
else if(ch==2){string id,n; int seller; double price; cout<<"ItemID Name SellerID StartPrice: "; cin>>id>>n>>seller>>price; s.addItem(Item(id,n,seller,price,Date(10,5,2026)));}
else if(ch==3){int uid; string iid; double a; cout<<"UserID ItemID Amount: "; cin>>uid>>iid>>a; s.bid(uid,iid,a);}
else if(ch==4){string iid; cin>>iid; s.closeAuction(iid);}
else if(ch==5){string iid; cin>>iid; s.showHistory(iid);}
else if(ch==6){s.report();}
else if(ch==7){s.save(); cout<<"Saved\n";}
}while(ch!=8);
return 0; }
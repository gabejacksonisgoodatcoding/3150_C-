// implement maze game
#include<vector>
using namespace std;
// Room
class Room
{
public:
  int GetPrize() const {return 1;}
};

// Room with a bomb
class RoomWithBomb : public Room
{
public:
  virtual int GetPrize() const {return -10;}
};

// Enchanted room 
class EnchantedRoom : public Room
{
public:
  virtual int GetPrize() const {return 20;}
};

// maze game
class MazeGame
{
public:
  MazeGame() {}
  ~MazeGame() {for(auto i: listRooms){delete i;}}
  
  // create a maze with two rooms and that is it!
  void CreateMaze()
  {
    Room *p1 = MakeRoom();
    listRooms.push_back(p1);
    Room *p2 = MakeRoom();
    listRooms.push_back(p2);
  }
  // get the total prize amount for the rooms
  int GetTotPrize() const
  {
    int total = 0;
    for(auto i: listRooms){
      total+=i->GetPrize();
    }
  }
  
  Room* MakeRoom(){} //
  
private:
  MazeGame* myMaze;
  vector<Room*> listRooms;
};

// bombed maze
class BombedMazeGame : public MazeGame
{
public:
  virtual Room* MakeRoom() {return new RoomWithBomb;}
};

// enchanted maze
class EnchantedMazeGame : public MazeGame
{
public:
  virtual Room* MakeRoom() {return new EnchantedRoom;}

};

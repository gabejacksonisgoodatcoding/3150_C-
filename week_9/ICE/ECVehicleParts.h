#ifndef _EC_VEHICLE_PARTS_H
#define _EC_VEHICLE_PARTS_H

// Engine type
enum EC_ENGINE_TYPE
{
  EC_ENGINE_4CYL = 0,
  EC_ENGINE_6CYL = 1,
  EC_ENGINE_ELECTRIC = 2
};

// Engine
class ECEngine 
{
public:
  ECEngine(EC_ENGINE_TYPE type) {
    if(type == EC_ENGINE_4CYL){
      cost = 1000;
    }
    if(type == EC_ENGINE_6CYL){
      cost = 1500;
    }
    if(type == EC_ENGINE_ELECTRIC){
      cost = 3000;
    }
  
  };
  // what to put here?
private:
  int cost;
};

// Wheel
class ECWheel 
{
public:
  ECWheel(int size);

};

// light
class ECLight 
{
public:

};

#endif

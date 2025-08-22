#include "ECTime.h"

ECTime::ECTime(int h, int m, int s) : hour(h), min(m), sec(s) {}

void ECTime::GetTime(int &h, int &m, int &s) const{
    h = hour;
    m = min;
    s = sec;
}

ECTime ECTime::operator+(const ECTime &TimeToAdd){
    ECTime res(0,0,0);
    res.sec = this->sec + TimeToAdd.sec;
    res.min = this->min = TimeToAdd.min;
    res.min += res.sec / 60;
    res.sec = res.sec % 60;
    res.hour = this->hour + TimeToAdd.hour;
    res.hour += res.min / 60;
    res.min = res.min % 60;
    return res;
}
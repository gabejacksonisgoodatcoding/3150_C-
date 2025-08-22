#ifndef _EC_STUDENT_H
#define _EC_STUDENT_H

#include <string>

// Student class
class ECStudent
{
public:
  ECStudent(const std::string &nameIn) {name = nameIn;} 
  double GetMT() const { return midterm; }
  void SetMT(double s) { midterm = s; }
  double GetFinal() const { return final; }
  void SetFinal(double s) { final = s; }
  double GetHW() const { return homework; }
  void SetHW(double s) { homework = s; }
  std::string GetName() const { return name; }
  // ave score: 20% HW, 30% Midterm, 50% Final
  double GetAve() const { return (.2 * homework + .3 * midterm + .5 * final); }

private:
  // ???
  string name;
  double midterm;
  double final;
  double homework;

};


#endif

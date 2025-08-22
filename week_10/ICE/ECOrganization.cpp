// Code for modeling a university's various units: department, office,
// college, etc

// Generic interface. 
class ECUnit
{
public:
  virtual ~ECUnit();
	virtual double GetBudget() const = 0;
};

// Department
class ECDepartment : public ECUnit
{
public:
	ECDepartment(int b)  : budget(b){}
	double GetBudget() const {return budget;}

private:
  int budget;
  
};

// Office
class ECOffice : public ECUnit
{
public:
  ECOffice(int b) : budget(b){}
  double GetBudget() const {return budget;}

private:
  int budget;
};

// Composite
class ECCompositeUnit : public ECUnit
{
public:
  ECCompositeUnit()  {}
  ~ECCompositeUnit()
  ...
  
  double GetBudget() const 
  { 
...
  }
  void AddChild(ECUnit *pUnit)
  {
...
  }

private:
  // your code here

};


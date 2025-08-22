#ifndef ECVECTOR_H
#define ECVECTOR_H

#include <vector>
#include <iostream>
#include <utility>
#include <cmath>

using namespace std;

template <class T>
class ECVector {
private:
	vector<T> coordinates; //coords is a vector of x, y, z, (etc) coordinates
	int dimension;

public:
    //default constructor that accepts coordinates and updates dimension
    ECVector(vector<T> _coordinates) : coordinates(_coordinates), dimension(_coordinates.size()){}
	

    //destructor
    virtual ~ECVector() {}
	
	//copy constructor
    ECVector(const ECVector& other) : coordinates(other.coordinates) {}

	//move constructor
    ECVector(ECVector&& other): coordinates(){
		coordinates = other.coordinates;
	}

	//copy assignment operator
    ECVector operator=(const ECVector& other){
		if(this != other){
			coordinates = other.coordinates;
		}
		return *this;
	}

	//move assignment operator
    ECVector operator=(ECVector&& other){
		if(this != other){
			coordinates = move(other.coordinates);
		}
		return *this;
	}
	
    //access individual elements (need both to read and modify from index)
	//read from index
    const T& operator[](const int& index) const{
		return coordinates[index];
	}
	//modify index
    T& operator[](const int& index){
		return coordinates[index];
	}

    //utility functions

    	int getDimension() const{
		
		return static_cast<int>(coordinates.size());
	}

	//returns magnitude of vector
	T getMagnitude() const{
		T total = 0;
		for(auto i: coordinates){
			total += (i*i);
		}
		return sqrt(total);
	}
	//return normalized vector (vector with same direction, but magnitude = 1)
	ECVector normalized(){

		vector<T> myvector;

		ECVector<T> copy(myvector);
		T magnitude = this->getMagnitude();
		for(auto i: coordinates){
			copy.coordinates.push_back(i / magnitude);
		}
		return copy;
	}

    //vector-vector operations: +, -, * (dot product)
	ECVector operator+(ECVector other){
		vector<T> myvector;

		ECVector<T> newvector(myvector);

		ECVector<T> thiscopy = *this;
		while(thiscopy.coordinates.size() != other.coordinates.size()){
			if(thiscopy.coordinates.size() > other.coordinates.size()){
				other.coordinates.push_back(0);
			}
			else if (thiscopy.coordinates.size() < other.coordinates.size()){
				thiscopy.coordinates.push_back(0);
			}

		}

		for(int i =0; i < thiscopy.coordinates.size(); i++){
			newvector.coordinates.push_back(thiscopy.coordinates[i] + other.coordinates[i]);
		}
		return newvector;
	}

	ECVector operator-(ECVector other){

		vector<T> myvector;

		ECVector<T> newvector(myvector);
		ECVector<T> thiscopy = *this;
		while(thiscopy.coordinates.size() != other.coordinates.size()){
			if(thiscopy.coordinates.size() > other.coordinates.size()){
				other.coordinates.push_back(0);
			}
			else if (thiscopy.coordinates.size() < other.coordinates.size()){
				thiscopy.coordinates.push_back(0);
			}

		}

		for(int i =0; i < thiscopy.coordinates.size(); i++){
			newvector.coordinates.push_back(thiscopy.coordinates[i] - other.coordinates[i]);
		}
		return newvector;
	}

	T operator*(ECVector other){

		T total = 0;
		if(this->coordinates.size() != other.coordinates.size()){
			throw invalid_argument("Vectors are not of same dimension");
		}

		for(int i =0; i < this->coordinates.size(); i++){
			total += this->coordinates[i] * other.coordinates[i];
		}

		return total;
	}
	 
    //scalar operations: *, /
	ECVector operator*(T scalar) const{

		vector<T> myvector;

		ECVector<T> newvector(myvector);

		for(int i =0; i < this->coordinates.size(); i++){
			newvector.coordinates.push_back(this->coordinates[i] * scalar);
		}

		return newvector;
	}


	template<typename U>
	ECVector operator/(U scalar)const{

		vector<T> myvector;

		ECVector<T> newvector(myvector);

		for(int i =0; i < this->coordinates.size(); i++){
			newvector.coordinates.push_back(this->coordinates[i] / scalar);
		}

		return newvector;
	}

    //print vector
    void display() const{
		cout<<"{"<<coordinates[0];
		for(int i=1;i<dimension;i++){
			cout<<",";
			cout<<coordinates[i];
		}
		cout<<"}"<<endl;
	}
};


template<typename T>
ECVector<T> operator*(const T& scalar, const ECVector<T> vec) {
    
    return vec * scalar;
}


template<typename T, typename U>

ECVector<T> operator/(const U& scalar, const ECVector<T> vec){

	vector<T> result;
	for (int i = 0; i < vec.getDimension(); ++i) {
		result.push_back(static_cast<T>(scalar) / vec[i]); 
	}
	return ECVector<T>(result);
}
#endif //ECVECTOR_H

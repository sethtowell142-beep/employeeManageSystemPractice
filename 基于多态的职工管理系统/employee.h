#pragma once
#include "worker.h"

class Employee :public Worker
{
public:
	Employee(int id, string name, int de);
	virtual void ShowInfor();
	virtual string getde();
};
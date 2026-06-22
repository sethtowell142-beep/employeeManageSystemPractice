#pragma once
#include "worker.h"

class agent :public Worker
{
public:
	agent(int id, string name, int de);
	virtual void ShowInfor();
	virtual string getde();
};
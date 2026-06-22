#pragma once
#include "worker.h"

class boss :public Worker
{
public:
	boss(int id, string name, int de);
	virtual void ShowInfor();
	virtual string getde();
};
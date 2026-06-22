#pragma once
#include <iostream>
using namespace std;
#include <string>

class Worker
{
public:
	virtual void ShowInfor() = 0;
	virtual string getde() = 0;
	int m_id;
	string m_name;
	int m_depart;
};
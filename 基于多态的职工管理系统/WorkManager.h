#pragma once
#include <iostream>
using namespace std;
#include "worker.h"
#include "employee.h"
#include "agent.h"
#include "boss.h"
#include <fstream>
#define FileName "empfile.txt"

class WorkManager
{
public:

	WorkManager();
	~WorkManager();
	void exitSystem();
	void show_menu();
	void addEmp();
	void save();
	int get_empnum();
	void initialize_arr();
	int m_empNum;
	void Show_emp();
	void Del_Emp();
	void modify_emp();
	int IsExist(int id);
	Worker** m_empArr;
	void Find_emp();
	void Sort_emp();
	void Clean_file();
	bool fileIsEmpty;
};
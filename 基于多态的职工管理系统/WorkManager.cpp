#include "WorkManager.h"

WorkManager::WorkManager()
{
	ifstream ifs;
	ifs.open(FileName, ios::in);
	if (!ifs.is_open())
	{
		cout << "file is not exist" << endl;
		this->m_empNum = 0;
		this->m_empArr = NULL;
		fileIsEmpty = true;

		ifs.close();
		return;
	}

	char ch;
	ifs >> ch;  //移走一个 判断是不是到头了
	if (ifs.eof())
	{
		cout << "file is empty" << endl;
		this->m_empNum = 0;
		this->m_empArr = NULL;
		fileIsEmpty = true;

		ifs.close();
		return;
	}
	this->m_empNum = get_empnum();
	//cout << "the number of employee is " << this->m_empNum << endl;
	this->m_empArr = new Worker * [this->m_empNum];
	initialize_arr();
	/*for (int i = 0;i < this->m_empNum;i++)
	{
		cout << this->m_empArr[i]->m_id << " "
			<< this->m_empArr[i]->m_name << " "
			<< this->m_empArr[i]->m_depart << endl;
	}*/
}

WorkManager::~WorkManager()
{
	
	if (this->m_empArr != NULL)
	{
		for (int i = 0;i < this->m_empNum;i++)
		{
			if (this->m_empArr[i] != NULL)
			{
				delete this->m_empArr[i];
			}
		}
		delete[] this->m_empArr;
		this->m_empArr = NULL;
	}
}

void WorkManager::show_menu()
{
	cout << "---------------------" << endl;
	cout << "---welcome you ------" << endl;
	cout << "---0 . exit       ---" << endl;
	cout << "---1 . add ----------" << endl;
	cout << "---2 . show----------" << endl;
	cout << "---3 . delete -------" << endl;
	cout << "---4 . revise     ---" << endl;
	cout << "---5 . seek ---------" << endl;
	cout << "---6 . order---------" << endl;
	cout << "---7 . delete all----" << endl;
	cout << "---------------------" << endl;
	cout << endl;
}



void WorkManager::exitSystem()
{
	cout << "see you again" << endl;
	system("pause");
	exit(0);
}



void WorkManager::addEmp()
{
	int addNum = 0;
	cout << "put in the number of person you want add" << endl;
	cin >> addNum;
	
	if (addNum > 0)
	{
		int Newsize = addNum + this->m_empNum;
		Worker** NewSpace = new Worker * [Newsize];
		if (this->m_empArr != NULL)
		{
			
			for (int i = 0;i < this->m_empNum;i++)
			{
				NewSpace[i] = this->m_empArr[i];
			}
			delete[]this->m_empArr;

		}
		for (int i = 0;i < addNum;i++)
		{
			int id;
			string name;
			int depart;
			cout << "put in id " <<"the "<<i+1<< endl;
			cin >> id;
			cout << "put in name " << "the " << i+1 << endl;
			cin >> name;
			cout << "put in department" << endl;
			cout << "1.employee" << endl;
			cout << "2.agent" << endl;
			cout << "3.boss" << endl;
			cin >> depart;
			Worker* w=NULL;
			switch (depart)
			{
			case 1:
				w = new Employee(id, name, 1);
				break;
			case 2:
				w = new agent(id, name, 2);
				break;
			case 3:
				w = new boss(id, name, 3);
				break;
			default:
				cout << "error" << endl;
				i--;
				continue;
				break;
			}
			NewSpace[this->m_empNum + i] = w;
		}
		this->m_empArr = NewSpace;
		this->m_empNum = Newsize;
		cout << "add " << addNum << " person " << endl;
		this->fileIsEmpty = false;
		this->save();
		
	}
	else
	{
		cout << "wrong number,put in again" << endl;
	}
	system("pause");
	system("cls");
}





void WorkManager::save()
{
	ofstream ofs;
	ofs.open(FileName, ios::out);
	for (int i = 0;i < this->m_empNum;i++)
	{
		ofs << this->m_empArr[i]->m_id << " "
			<< this->m_empArr[i]->m_name << " "
			<< this->m_empArr[i]->m_depart << endl;
	}
	ofs.close();
}



int WorkManager::get_empnum()
{
	ifstream ifs;
	ifs.open(FileName, ios::in);
	int num = 0;
	int id;
	string name;
	int depart;
	while (ifs >> id && ifs >> name && ifs >> depart)
	{
		num++;
	}
	ifs.close();
	return num;

}



void WorkManager::initialize_arr()
{
	ifstream ifs;
	ifs.open(FileName, ios::in);
	int num = 0;
	int id;
	string name;
	int depart;
	while (ifs >> id && ifs >> name && ifs >> depart)
	{
		Worker* w = NULL;
		if (depart == 1)
		{
			w = new Employee(id, name, 1);
		}
		else if (depart == 2)
		{
			w = new agent(id, name, 2);
		}
		else
		{
			w = new boss(id, name, 3);
		}
		this->m_empArr[num] = w;
		num++;
	}
	ifs.close();
}



void WorkManager::Show_emp()
{
	if (fileIsEmpty)
	{
		cout << "file is empty" << endl;
	}
	else
	{
		for (int i = 0;i < this->m_empNum;i++)
		{
			this->m_empArr[i]->ShowInfor();
		}
	}
	system("pause");
	system("cls");
}




int WorkManager::IsExist(int id)
{
	int index = -1;
	for (int i = 0;i < this->m_empNum;i++)
	{
		if (id == this->m_empArr[i]->m_id)
		{
			index = i;
			break;
		}
	}
	return index;
}



void WorkManager::Del_Emp()
{
	if (this->fileIsEmpty)
	{
		cout << "file is  not existent" << endl;
	}
	else
	{
		cout << "put in the id of the employee you want delete" << endl;
		int id = 0;
		cin >> id;
		int index = this->IsExist(id);
		if (index == -1)
		{
			cout << "the employee is not existent" << endl;
		}
		else
		{
			for (int i = index;i < this->m_empNum - 1;i++)
			{
				this->m_empArr[i] = this->m_empArr[i + 1];
			}
			this->m_empNum--;
			this->save();
			cout << "you have kicked out the employee" << endl;
		}
	}
	system("pause");
	system("cls");
}



void WorkManager::modify_emp()
{
	if (this->fileIsEmpty)
	{
		cout << "file is  not existent" << endl;
	}
	else
	{
		cout << "put in the id of the employee you want modify" << endl;
		int idd = 0;
		cin >> idd;
		int index = this->IsExist(idd);
		if (index == -1)
		{
			cout << "the employee is not existent" << endl;
		}
		else
		{
			delete this->m_empArr[index];
			int id;
			string name;
			int depart;
			cout << "put in id "  << endl;
			cin >> id;
			cout << "put in name " << endl;
			cin >> name;
			cout << "put in department" << endl;
			cout << "1.employee" << endl;
			cout << "2.agent" << endl;
			cout << "3.boss" << endl;
			cin >> depart;
			Worker* w = NULL;
			switch (depart)
			{
			case 1:
				w = new Employee(id, name, 1);
				break;
			case 2:
				w = new agent(id, name, 2);
				break;
			case 3:
				w = new boss(id, name, 3);
				break;
			default:
				cout << "error" << endl;
				break;
			}
			this->m_empArr[index] = w;
			this->save();
		}
	}
	system("pause");
	system("cls");
}


void WorkManager::Find_emp()
{
	if (this->fileIsEmpty)
	{
		cout << "file is  not existent" << endl;
	}
	else
	{
		cout << "choose the method you want" << endl;
		cout << "1.base on id" << endl;
		cout << "2.base on name" << endl;
		int select = 0;
		cin >> select;
		if (select == 1)
		{
			cout << "put in id" << endl;
			int id = 0;
			cin >> id;
			int ret = IsExist(id);
			if (ret != -1)
			{
				cout << "find it" << endl;
				this->m_empArr[ret]->ShowInfor();
			}
			else
			{
				cout << "the person is not existent" << endl;
			}
		}
		else if (select == 2)
		{
			cout << "put in name" << endl;
			string name;
			cin >> name;
			bool flag = false;
			for (int i = 0;i < this->m_empNum;i++)
			{
				if (this->m_empArr[i]->m_name == name)
				{
					cout << "find it" << endl;
					this->m_empArr[i]->ShowInfor();
					flag = true;
				}
			}
			if (flag == false)
			{
				cout << "the person is not existent" << endl;
			}
		}
		else
		{
			cout << "wrong input" << endl;
		}
	}
	system("pause");
	system("cls");
}


void WorkManager::Sort_emp()
{
	if (this->fileIsEmpty)
	{
		cout << "file is  not existent" << endl;
	}
	else
	{
		cout << "select the order" << endl;
		cout << "1.in ascending order" << endl;
		cout << "2.in descending order" << endl;
		int choice = 0;
		cin >> choice;
		for (int i = 0;i < this->m_empNum - 1;i++) //选择排序 划分排序区和未排序区 使用另一个指针和未排序区比大小
		{
			int p = i;
			for (int j = i + 1;j < this->m_empNum;j++)
			{
				if (choice == 1)
				{
					if (this->m_empArr[p]->m_id > this->m_empArr[j]->m_id)
					{
						p = j;
					}
				}
				else
				{
					if (this->m_empArr[p]->m_id < this->m_empArr[j]->m_id)
					{
						p = j;
					}
				}
			}
			if (p != i)
			{
				Worker* temp = this->m_empArr[p];
				this->m_empArr[p] = this->m_empArr[i];
				this->m_empArr[i] = temp;
			}
		}
		this->save();
		this->Show_emp();
	}
}


void WorkManager::Clean_file()
{
	cout << "do you want clean the file" << endl;
	cout << "1.yes" << endl;
	cout << "2.no" << endl;
	int select = 0;
	cin >> select;
	if (select == 1)
	{
		ofstream ofs;
		ofs.open(FileName, ios::trunc);
		ofs.close();
		if (this->m_empArr != NULL)
		{
			for (int i = 0;i < this->m_empNum;i++)
			{
				if (this->m_empArr[i] != NULL)
				{
					delete this->m_empArr[i];
					this->m_empArr[i] = NULL;
				}
			}
			delete[] this->m_empArr;
			this->m_empArr = NULL;
			this->m_empNum = 0;
			this->fileIsEmpty = true;
		}
		cout << "it has been cleaned " << endl;
	}
	system("pause");
	system("cls");
}
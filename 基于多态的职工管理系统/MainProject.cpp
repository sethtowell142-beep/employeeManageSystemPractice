#include <iostream>
using  namespace std;
#include "WorkManager.h"
#include "worker.h"
#include "employee.h"
#include "agent.h"
#include "boss.h"
int main()
{
	//Worker* w = NULL;
	//w = new Employee(1, "jack", 1);
	//w->ShowInfor();
	//delete w;
	//w = new agent(2, "dipper", 2);
	//w->ShowInfor();
	//delete w;
	//w = new boss(3, "mabel", 3);
	//w->ShowInfor();
	//delete w;
	WorkManager wm;
	int choice = 0;
	while (true)
	{
		wm.show_menu();
		cout << "choose the func" << endl;
		cin >> choice;
		switch (choice)
		{
		case 0:
			wm.exitSystem();
			break;
		case 1:
			wm.addEmp();
			break;
		case 2:
			wm.Show_emp();
			break;
		case 3:
			wm.Del_Emp();
			break;
		case 4:
			wm.modify_emp();
			break;
		case 5:
			wm.Find_emp();
			break;
		case 6:
			wm.Sort_emp();
			break;
		case 7:
			wm.Clean_file();
			break;
		default:
			system("cls");
			break;
		}
	}

	system("pause");
	return 0;
}
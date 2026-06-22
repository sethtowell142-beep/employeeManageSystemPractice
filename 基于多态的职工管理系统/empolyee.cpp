#include "employee.h"
Employee::Employee(int id, string name, int de)
{
	this->m_id = id;
	this->m_name = name;
	this->m_depart = de;
}
void Employee::ShowInfor()
{
	cout << "id  " << m_id << "\tname  " << m_name << "\t class " << this->getde() <<"\t  product value "<< endl;
 }
string Employee::getde()
{
	return "employee";
 }
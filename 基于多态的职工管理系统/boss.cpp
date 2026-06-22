#include "boss.h"

boss::boss(int id, string name, int de)
{
	this->m_id = id;
	this->m_name = name;
	this->m_depart = de;
}
void boss::ShowInfor()
{
	cout << "id  " << m_id << "\tname  " << m_name << "\t class " << this->getde() << "\t  gain profit " << endl;
 }
string boss::getde()
{
	return "boss";
}
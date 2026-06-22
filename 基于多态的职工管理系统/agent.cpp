#include "agent.h"

agent::agent(int id, string name, int de)
{
	this->m_id = id;
	this->m_name = name;
	this->m_depart = de;
}
void agent::ShowInfor()
{
	cout << "id  " << m_id << "\tname  " << m_name << "\t class " << this->getde() << "\t  control employee " << endl;
}
string agent::getde()
{
	return "agent";
}
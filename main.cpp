#include <iostream>
#include "Keeper.h"
#include "FamilyMember.h"

int main()
{
	std::cout << "=== Family Tree System - Basic Test ===" << std::endl;

	Keeper familyTree;

	// Test basic functionality
	familyTree.add(new FamilyMember("John Smith", "15.05.1980"));
	familyTree.add(new FamilyMember("Mary Smith", "20.08.1985"));
	familyTree.add(new FamilyMember("Bob Smith", "10.03.2010"));

	std::cout << "\n=== Displaying All Members ===" << std::endl;
	familyTree.displayAll();

	std::cout << "Total members: " << familyTree.getSize() << std::endl;

	return 0;
}
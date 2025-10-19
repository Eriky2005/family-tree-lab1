#include <iostream>
#include <limits>
#include "Keeper.h"
#include "FamilyMember.h"

void displayMenu()
{
	std::cout << "\n=== Family Tree System ===" << std::endl;
	std::cout << "1. Add family member" << std::endl;
	std::cout << "2. Display all members" << std::endl;
	std::cout << "3. Edit member" << std::endl;
	std::cout << "4. Remove member" << std::endl;
	std::cout << "5. Set relationships" << std::endl;
	std::cout << "6. Display relationships" << std::endl;
	std::cout << "7. Save to file" << std::endl;
	std::cout << "8. Load from file" << std::endl;
	std::cout << "0. Exit" << std::endl;
	std::cout << "Choose option: ";
}

void addMember(Keeper &keeper)
{
	std::cout << "\n=== Add Family Member ===" << std::endl;

	char name[100], birthDate[20], deathDate[20];
	std::cout << "Enter full name: ";
	std::cin.getline(name, 100);

	std::cout << "Enter birth date (DD.MM.YYYY): ";
	std::cin.getline(birthDate, 20);

	std::cout << "Enter death date (DD.MM.YYYY or empty if alive): ";
	std::cin.getline(deathDate, 20);

	try
	{
		FamilyMember *member;
		if (strlen(deathDate) > 0)
		{
			member = new FamilyMember(name, birthDate, deathDate);
		}
		else
		{
			member = new FamilyMember(name, birthDate);
		}
		keeper.add(member);
		std::cout << "Member added successfully!" << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
}

void setRelationships(Keeper &keeper)
{
	if (keeper.getSize() < 2)
	{
		std::cout << "Need at least 2 members to set relationships." << std::endl;
		return;
	}

	std::cout << "\n=== Set Relationships ===" << std::endl;
	keeper.displayAll();

	int member1, member2;
	std::cout << "Select first member (1-" << keeper.getSize() << "): ";
	std::cin >> member1;
	std::cin.ignore();

	std::cout << "Select second member (1-" << keeper.getSize() << "): ";
	std::cin >> member2;
	std::cin.ignore();

	if (member1 < 1 || member1 > keeper.getSize() ||
		member2 < 1 || member2 > keeper.getSize())
	{
		std::cout << "Invalid selection!" << std::endl;
		return;
	}

	FamilyMember *m1 = dynamic_cast<FamilyMember *>(keeper.getItem(member1 - 1));
	FamilyMember *m2 = dynamic_cast<FamilyMember *>(keeper.getItem(member2 - 1));

	if (!m1 || !m2)
	{
		std::cout << "Invalid members!" << std::endl;
		return;
	}

	std::cout << "\nSet relationship:" << std::endl;
	std::cout << "1. Set as spouse" << std::endl;
	std::cout << "2. Set as parent-child" << std::endl;
	std::cout << "Choose option: ";

	int choice;
	std::cin >> choice;
	std::cin.ignore();

	try
	{
		if (choice == 1)
		{
			m1->setSpouse(m2);
			std::cout << "Spouse relationship set!" << std::endl;
		}
		else if (choice == 2)
		{
			std::cout << "Set as: 1. Father 2. Mother 3. Child: ";
			int relType;
			std::cin >> relType;
			std::cin.ignore();

			if (relType == 1)
				m2->setFather(m1);
			else if (relType == 2)
				m2->setMother(m1);
			else if (relType == 3)
				m1->addChild(m2);
			else
				std::cout << "Invalid choice!" << std::endl;
		}
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: " << e.what() << std::endl;
	}
}

int main()
{
	Keeper familyTree;
	int choice;

	do
	{
		displayMenu();
		std::cin >> choice;
		std::cin.ignore();

		switch (choice)
		{
		case 1:
			addMember(familyTree);
			break;
		case 2:
			familyTree.displayAll();
			break;
		case 3:
			if (familyTree.getSize() > 0)
			{
				familyTree.displayAll();
				std::cout << "Select member to edit (1-" << familyTree.getSize() << "): ";
				int index;
				std::cin >> index;
				std::cin.ignore();
				if (index >= 1 && index <= familyTree.getSize())
				{
					familyTree.getItem(index - 1)->edit();
				}
			}
			break;
		case 4:
			if (familyTree.getSize() > 0)
			{
				familyTree.displayAll();
				std::cout << "Select member to remove (1-" << familyTree.getSize() << "): ";
				int index;
				std::cin >> index;
				std::cin.ignore();
				if (index >= 1 && index <= familyTree.getSize())
				{
					familyTree.remove(index - 1);
				}
			}
			break;
		case 5:
			setRelationships(familyTree);
			break;
		case 6:
			if (familyTree.getSize() > 0)
			{
				familyTree.displayAll();
				std::cout << "Select member to show relationships (1-" << familyTree.getSize() << "): ";
				int index;
				std::cin >> index;
				std::cin.ignore();
				if (index >= 1 && index <= familyTree.getSize())
				{
					FamilyMember *m = dynamic_cast<FamilyMember *>(familyTree.getItem(index - 1));
					if (m)
						m->displayRelationships();
				}
			}
			break;
		case 0:
			std::cout << "Goodbye!" << std::endl;
			break;
		default:
			std::cout << "Invalid option!" << std::endl;
		}
	} while (choice != 0);

	return 0;
}
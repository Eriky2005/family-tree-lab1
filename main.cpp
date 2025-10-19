#include <iostream>
#include <limits>
#include <cstring>
#include "Keeper.h"
#include "FamilyMember.h"

void displayMainMenu()
{
	std::cout << "\n=== Family Tree System ===" << std::endl;
	std::cout << "1. Add family member" << std::endl;
	std::cout << "2. Display all members" << std::endl;
	std::cout << "3. Edit member" << std::endl;
	std::cout << "4. Remove member" << std::endl;
	std::cout << "5. Manage relationships" << std::endl;
	std::cout << "6. Display member details" << std::endl;
	std::cout << "7. Save to file" << std::endl;
	std::cout << "8. Load from file" << std::endl;
	std::cout << "0. Exit" << std::endl;
	std::cout << "Choose option: ";
}

void displayRelationshipMenu()
{
	std::cout << "\n=== Relationship Management ===" << std::endl;
	std::cout << "1. Set parents" << std::endl;
	std::cout << "2. Set spouse" << std::endl;
	std::cout << "3. Add child" << std::endl;
	std::cout << "4. Remove relationship" << std::endl;
	std::cout << "0. Back to main menu" << std::endl;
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

void manageRelationships(Keeper &keeper)
{
	if (keeper.getSize() < 2)
	{
		std::cout << "Need at least 2 members to manage relationships." << std::endl;
		return;
	}

	int choice;
	do
	{
		displayRelationshipMenu();
		std::cin >> choice;
		std::cin.ignore();

		if (choice == 0)
			break;

		if (choice < 1 || choice > 4)
		{
			std::cout << "Invalid option!" << std::endl;
			continue;
		}

		std::cout << "\nAvailable members:" << std::endl;
		keeper.displayAll();

		int memberIndex;
		std::cout << "Select member (1-" << keeper.getSize() << "): ";
		std::cin >> memberIndex;
		std::cin.ignore();

		if (memberIndex < 1 || memberIndex > keeper.getSize())
		{
			std::cout << "Invalid selection!" << std::endl;
			continue;
		}

		FamilyMember *current = dynamic_cast<FamilyMember *>(keeper.getItem(memberIndex - 1));

		try
		{
			switch (choice)
			{
			case 1:
			{ // Set parents
				int fatherIndex, motherIndex;
				std::cout << "Select father (0 for none, 1-" << keeper.getSize() << "): ";
				std::cin >> fatherIndex;
				std::cin.ignore();

				std::cout << "Select mother (0 for none, 1-" << keeper.getSize() << "): ";
				std::cin >> motherIndex;
				std::cin.ignore();

				if (fatherIndex > 0 && fatherIndex <= keeper.getSize())
				{
					current->setFather(dynamic_cast<FamilyMember *>(keeper.getItem(fatherIndex - 1)));
				}
				if (motherIndex > 0 && motherIndex <= keeper.getSize())
				{
					current->setMother(dynamic_cast<FamilyMember *>(keeper.getItem(motherIndex - 1)));
				}
				std::cout << "Parents set successfully!" << std::endl;
				break;
			}
			case 2:
			{ // Set spouse
				int spouseIndex;
				std::cout << "Select spouse (1-" << keeper.getSize() << "): ";
				std::cin >> spouseIndex;
				std::cin.ignore();

				if (spouseIndex >= 1 && spouseIndex <= keeper.getSize())
				{
					current->setSpouse(dynamic_cast<FamilyMember *>(keeper.getItem(spouseIndex - 1)));
					std::cout << "Spouse set successfully!" << std::endl;
				}
				break;
			}
			case 3:
			{ // Add child
				int childIndex;
				std::cout << "Select child to add (1-" << keeper.getSize() << "): ";
				std::cin >> childIndex;
				std::cin.ignore();

				if (childIndex >= 1 && childIndex <= keeper.getSize())
				{
					current->addChild(dynamic_cast<FamilyMember *>(keeper.getItem(childIndex - 1)));
					std::cout << "Child added successfully!" << std::endl;
				}
				break;
			}
			case 4:
			{ // Remove relationships
				current->clearRelationships();
				std::cout << "All relationships cleared for " << current->getFullName() << std::endl;
				break;
			}
			}
		}
		catch (const std::exception &e)
		{
			std::cout << "Error: " << e.what() << std::endl;
		}

	} while (choice != 0);
}

int main()
{
	Keeper familyTree;
	int choice;

	std::cout << "=== Family Tree Management System ===" << std::endl;
	std::cout << "All constructors and destructors will be displayed during operation" << std::endl;

	do
	{
		displayMainMenu();
		std::cin >> choice;
		std::cin.ignore();

		try
		{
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
					else
					{
						std::cout << "Invalid selection!" << std::endl;
					}
				}
				else
				{
					std::cout << "No members to edit!" << std::endl;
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
						std::cout << "Member removed successfully!" << std::endl;
					}
					else
					{
						std::cout << "Invalid selection!" << std::endl;
					}
				}
				else
				{
					std::cout << "No members to remove!" << std::endl;
				}
				break;
			case 5:
				manageRelationships(familyTree);
				break;
			case 6:
				if (familyTree.getSize() > 0)
				{
					familyTree.displayAll();
					std::cout << "Select member to show details (1-" << familyTree.getSize() << "): ";
					int index;
					std::cin >> index;
					std::cin.ignore();
					if (index >= 1 && index <= familyTree.getSize())
					{
						FamilyMember *m = dynamic_cast<FamilyMember *>(familyTree.getItem(index - 1));
						if (m)
							m->displayDetailed();
					}
				}
				break;
			case 7:
			{
				char filename[100];
				std::cout << "Enter filename to save: ";
				std::cin.getline(filename, 100);
				familyTree.saveToFile(filename);
				break;
			}
			case 8:
			{
				char filename[100];
				std::cout << "Enter filename to load: ";
				std::cin.getline(filename, 100);
				familyTree.loadFromFile(filename);
				break;
			}
			case 0:
				std::cout << "Goodbye!" << std::endl;
				break;
			default:
				std::cout << "Invalid option!" << std::endl;
			}
		}
		catch (const std::exception &e)
		{
			std::cout << "Error: " << e.what() << std::endl;
		}

	} while (choice != 0);

	return 0;
}
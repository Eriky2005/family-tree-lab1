#include "FamilyMember.h"
#include <iostream>
#include <sstream>
#include <ctime>
#include <stdexcept>

class InvalidDateException : public std::exception
{
private:
	char *message;

public:
	InvalidDateException(const char *msg)
	{
		message = new char[strlen(msg) + 1];
		strcpy(message, msg);
	}
	~InvalidDateException() { delete[] message; }
	const char *what() const noexcept override { return message; }
};

class RelationshipException : public std::exception
{
private:
	char *message;

public:
	RelationshipException(const char *msg)
	{
		message = new char[strlen(msg) + 1];
		strcpy(message, msg);
	}
	~RelationshipException() { delete[] message; }
	const char *what() const noexcept override { return message; }
};

FamilyMember::FamilyMember()
	: fullName(nullptr), birthDate(nullptr), deathDate(nullptr), age(0),
	  father(nullptr), mother(nullptr), spouse(nullptr), children(nullptr),
	  childrenCount(0), childrenCapacity(5)
{
	children = new FamilyMember *[childrenCapacity];
	for (int i = 0; i < childrenCapacity; i++)
	{
		children[i] = nullptr;
	}
	std::cout << "FamilyMember: Default constructor called" << std::endl;
}

FamilyMember::FamilyMember(const char *name, const char *bDate, const char *dDate)
	: father(nullptr), mother(nullptr), spouse(nullptr), children(nullptr),
	  childrenCount(0), childrenCapacity(5)
{
	if (!name || strlen(name) == 0)
	{
		throw InvalidDateException("Name cannot be empty");
	}
	fullName = new char[strlen(name) + 1];
	strcpy(fullName, name);

	if (!isValidDate(bDate))
	{
		throw InvalidDateException("Invalid birth date format (use DD.MM.YYYY)");
	}
	birthDate = new char[strlen(bDate) + 1];
	strcpy(birthDate, bDate);

	if (dDate && strlen(dDate) > 0)
	{
		if (!isValidDate(dDate))
		{
			throw InvalidDateException("Invalid death date format (use DD.MM.YYYY)");
		}
		deathDate = new char[strlen(dDate) + 1];
		strcpy(deathDate, dDate);
	}
	else
	{
		deathDate = nullptr;
	}

	children = new FamilyMember *[childrenCapacity];
	for (int i = 0; i < childrenCapacity; i++)
	{
		children[i] = nullptr;
	}

	calculateAge();
	std::cout << "FamilyMember: Parameterized constructor called for " << fullName << std::endl;
}

FamilyMember::FamilyMember(const FamilyMember &other)
	: father(nullptr), mother(nullptr), spouse(nullptr), children(nullptr),
	  childrenCount(0), childrenCapacity(other.childrenCapacity)
{
	fullName = new char[strlen(other.fullName) + 1];
	strcpy(fullName, other.fullName);

	birthDate = new char[strlen(other.birthDate) + 1];
	strcpy(birthDate, other.birthDate);

	if (other.deathDate)
	{
		deathDate = new char[strlen(other.deathDate) + 1];
		strcpy(deathDate, other.deathDate);
	}
	else
	{
		deathDate = nullptr;
	}

	age = other.age;

	children = new FamilyMember *[childrenCapacity];
	for (int i = 0; i < childrenCapacity; i++)
	{
		children[i] = nullptr;
	}

	std::cout << "FamilyMember: Copy constructor called for " << fullName << std::endl;
}

FamilyMember::~FamilyMember()
{
	// Сохраняем имя перед освобождением памяти
	std::string name = (fullName ? fullName : "unknown");

	delete[] fullName;
	delete[] birthDate;
	delete[] deathDate;
	delete[] children;

	std::cout << "FamilyMember: Destructor called for " << name << std::endl;
}

FamilyMember &FamilyMember::operator=(const FamilyMember &other)
{
	if (this != &other)
	{
		delete[] fullName;
		delete[] birthDate;
		delete[] deathDate;
		delete[] children;

		fullName = new char[strlen(other.fullName) + 1];
		strcpy(fullName, other.fullName);

		birthDate = new char[strlen(other.birthDate) + 1];
		strcpy(birthDate, other.birthDate);

		if (other.deathDate)
		{
			deathDate = new char[strlen(other.deathDate) + 1];
			strcpy(deathDate, other.deathDate);
		}
		else
		{
			deathDate = nullptr;
		}

		age = other.age;

		childrenCapacity = other.childrenCapacity;
		childrenCount = 0;
		children = new FamilyMember *[childrenCapacity];
		for (int i = 0; i < childrenCapacity; i++)
		{
			children[i] = nullptr;
		}
	}
	std::cout << "FamilyMember: Assignment operator called for " << fullName << std::endl;
	return *this;
}

void FamilyMember::calculateAge()
{
	if (!birthDate)
		return;

	int birth_day, birth_month, birth_year;
	sscanf(birthDate, "%d.%d.%d", &birth_day, &birth_month, &birth_year);

	// Get current date
	std::time_t now = std::time(nullptr);
	std::tm *current_tm = std::localtime(&now);

	int current_year = current_tm->tm_year + 1900;
	int current_month = current_tm->tm_mon + 1;
	int current_day = current_tm->tm_mday;

	// Calculate age
	age = current_year - birth_year;

	// Adjust if birthday hasn't occurred yet this year
	if (current_month < birth_month ||
		(current_month == birth_month && current_day < birth_day))
	{
		age--;
	}

	// If death date exists, calculate age at death
	if (deathDate)
	{
		int death_day, death_month, death_year;
		sscanf(deathDate, "%d.%d.%d", &death_day, &death_month, &death_year);

		age = death_year - birth_year;
		if (death_month < birth_month ||
			(death_month == birth_month && death_day < birth_day))
		{
			age--;
		}
	}
}

bool FamilyMember::isValidDate(const char *date) const
{
	if (!date || strlen(date) != 10)
		return false;
	if (date[2] != '.' || date[5] != '.')
		return false;

	int day, month, year;
	if (sscanf(date, "%d.%d.%d", &day, &month, &year) != 3)
		return false;

	if (year < 1900 || year > 2100)
		return false;
	if (month < 1 || month > 12)
		return false;

	// Check days in month
	int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	// Leap year check
	if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)))
	{
		daysInMonth[1] = 29;
	}

	if (day < 1 || day > daysInMonth[month - 1])
		return false;

	return true;
}

void FamilyMember::resizeChildren()
{
	if (childrenCount >= childrenCapacity)
	{
		int newCapacity = childrenCapacity * 2;
		FamilyMember **newChildren = new FamilyMember *[newCapacity];

		for (int i = 0; i < childrenCount; i++)
		{
			newChildren[i] = children[i];
		}
		for (int i = childrenCount; i < newCapacity; i++)
		{
			newChildren[i] = nullptr;
		}

		delete[] children;
		children = newChildren;
		childrenCapacity = newCapacity;
	}
}

void FamilyMember::setFather(FamilyMember *f, bool updateReverse)
{
	if (f == this)
		throw RelationshipException("Cannot be own father");
	if (f == mother)
		throw RelationshipException("Father cannot be the same as mother");

	father = f;
	if (f && updateReverse)
	{
		f->addChild(this, false);
	}
}

void FamilyMember::setMother(FamilyMember *m, bool updateReverse)
{
	if (m == this)
		throw RelationshipException("Cannot be own mother");
	if (m == father)
		throw RelationshipException("Mother cannot be the same as father");

	mother = m;
	if (m && updateReverse)
	{
		m->addChild(this, false);
	}
}

void FamilyMember::setSpouse(FamilyMember *s, bool updateReverse)
{
	if (s == this)
		throw RelationshipException("Cannot be spouse to yourself");

	spouse = s;
	if (s && updateReverse && s->getSpouse() != this)
	{
		s->setSpouse(this, false);
	}
}

void FamilyMember::addChild(FamilyMember *child, bool updateReverse)
{
	if (child == this)
		throw RelationshipException("Cannot be own child");
	if (isChild(child))
		return;

	resizeChildren();
	children[childrenCount++] = child;

	if (updateReverse)
	{
		if (!child->getFather() && child->getMother() != this)
		{
			child->setFather(this, false);
		}
		else if (!child->getMother() && child->getFather() != this)
		{
			child->setMother(this, false);
		}
	}
}

bool FamilyMember::isChild(FamilyMember *child) const
{
	for (int i = 0; i < childrenCount; i++)
	{
		if (children[i] == child)
			return true;
	}
	return false;
}

FamilyMember *FamilyMember::getChild(int index) const
{
	if (index < 0 || index >= childrenCount)
		return nullptr;
	return children[index];
}

void FamilyMember::removeChild(FamilyMember *child, bool updateReverse)
{
	for (int i = 0; i < childrenCount; i++)
	{
		if (children[i] == child)
		{
			for (int j = i; j < childrenCount - 1; j++)
			{
				children[j] = children[j + 1];
			}
			children[--childrenCount] = nullptr;

			if (updateReverse)
			{
				if (child->getFather() == this)
					child->setFather(nullptr, false);
				if (child->getMother() == this)
					child->setMother(nullptr, false);
			}
			break;
		}
	}
}

void FamilyMember::clearRelationships()
{
	if (father)
		father->removeChild(this, false);
	if (mother)
		mother->removeChild(this, false);
	if (spouse)
		spouse->setSpouse(nullptr, false);

	for (int i = 0; i < childrenCount; i++)
	{
		if (children[i])
		{
			if (children[i]->getFather() == this)
				children[i]->setFather(nullptr, false);
			if (children[i]->getMother() == this)
				children[i]->setMother(nullptr, false);
		}
	}

	father = nullptr;
	mother = nullptr;
	spouse = nullptr;
	childrenCount = 0;
}

void FamilyMember::displayRelationships() const
{
	std::cout << "\n=== Relationships for " << fullName << " ===" << std::endl;
	std::cout << "Father: " << (father ? father->getFullName() : "Unknown") << std::endl;
	std::cout << "Mother: " << (mother ? mother->getFullName() : "Unknown") << std::endl;
	std::cout << "Spouse: " << (spouse ? spouse->getFullName() : "None") << std::endl;
	std::cout << "Children (" << childrenCount << "): ";
	if (childrenCount == 0)
	{
		std::cout << "None";
	}
	else
	{
		for (int i = 0; i < childrenCount; i++)
		{
			std::cout << children[i]->getFullName();
			if (i < childrenCount - 1)
				std::cout << ", ";
		}
	}
	std::cout << std::endl;
}

void FamilyMember::displayDetailed() const
{
	display();
	displayRelationships();
}

bool FamilyMember::isRelatedTo(const FamilyMember *other) const
{
	if (!other)
		return false;
	return (father == other || mother == other || spouse == other || isChild(const_cast<FamilyMember *>(other)));
}

void FamilyMember::setFullName(const char *name)
{
	if (!name || strlen(name) == 0)
	{
		throw InvalidDateException("Name cannot be empty");
	}
	delete[] fullName;
	fullName = new char[strlen(name) + 1];
	strcpy(fullName, name);
}

void FamilyMember::setBirthDate(const char *date)
{
	if (!isValidDate(date))
	{
		throw InvalidDateException("Invalid date format (use DD.MM.YYYY)");
	}
	delete[] birthDate;
	birthDate = new char[strlen(date) + 1];
	strcpy(birthDate, date);
	calculateAge();
}

void FamilyMember::setDeathDate(const char *date)
{
	if (date && strlen(date) > 0)
	{
		if (!isValidDate(date))
		{
			throw InvalidDateException("Invalid death date format (use DD.MM.YYYY)");
		}
		delete[] deathDate;
		deathDate = new char[strlen(date) + 1];
		strcpy(deathDate, date);
	}
	else
	{
		delete[] deathDate;
		deathDate = nullptr;
	}
}

void FamilyMember::display() const
{
	std::cout << "\n=== Family Member ===" << std::endl;
	std::cout << "Name: " << fullName << std::endl;
	std::cout << "Birth Date: " << birthDate << std::endl;
	std::cout << "Death Date: " << (deathDate ? deathDate : "Still alive") << std::endl;
	std::cout << "Age: " << age << std::endl;
}

void FamilyMember::edit()
{
	std::cout << "\n=== Editing " << fullName << " ===" << std::endl;

	char buffer[100];
	std::cout << "Enter new name (current: " << fullName << "): ";
	std::cin.getline(buffer, 100);
	if (strlen(buffer) > 0)
	{
		setFullName(buffer);
	}

	std::cout << "Enter new birth date DD.MM.YYYY (current: " << birthDate << "): ";
	std::cin.getline(buffer, 100);
	if (strlen(buffer) > 0)
	{
		setBirthDate(buffer);
	}

	std::cout << "Enter death date DD.MM.YYYY or empty if alive (current: "
			  << (deathDate ? deathDate : "Alive") << "): ";
	std::cin.getline(buffer, 100);
	if (strlen(buffer) > 0)
	{
		setDeathDate(buffer);
	}
	else
	{
		setDeathDate(nullptr);
	}
}

void FamilyMember::saveToFile(std::ostream &os) const
{
	os << fullName << "\n";
	os << birthDate << "\n";
	os << (deathDate ? deathDate : "ALIVE") << "\n";
	os << age << "\n";
}

void FamilyMember::loadFromFile(std::istream &is)
{
	char buffer[100];

	is.getline(buffer, 100);
	setFullName(buffer);

	is.getline(buffer, 100);
	setBirthDate(buffer);

	is.getline(buffer, 100);
	if (strcmp(buffer, "ALIVE") != 0)
	{
		setDeathDate(buffer);
	}
	else
	{
		setDeathDate(nullptr);
	}

	is >> age;
	is.ignore();
}

const char *FamilyMember::getName() const
{
	return fullName;
}
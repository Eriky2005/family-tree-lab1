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

FamilyMember::FamilyMember()
	: fullName(nullptr), birthDate(nullptr), deathDate(nullptr), age(0)
{
	std::cout << "FamilyMember: Default constructor called" << std::endl;
}

FamilyMember::FamilyMember(const char *name, const char *bDate, const char *dDate)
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

	calculateAge();
	std::cout << "FamilyMember: Parameterized constructor called for " << fullName << std::endl;
}

FamilyMember::FamilyMember(const FamilyMember &other)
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
	std::cout << "FamilyMember: Copy constructor called for " << fullName << std::endl;
}

FamilyMember::~FamilyMember()
{
	delete[] fullName;
	delete[] birthDate;
	delete[] deathDate;
	std::cout << "FamilyMember: Destructor called for " << (fullName ? fullName : "unknown") << std::endl;
}

FamilyMember &FamilyMember::operator=(const FamilyMember &other)
{
	if (this != &other)
	{
		delete[] fullName;
		delete[] birthDate;
		delete[] deathDate;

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
	}
	std::cout << "FamilyMember: Assignment operator called for " << fullName << std::endl;
	return *this;
}

void FamilyMember::calculateAge()
{
	if (!birthDate)
		return;

	std::tm birth_tm = {};
	sscanf(birthDate, "%d.%d.%d", &birth_tm.tm_mday, &birth_tm.tm_mon, &birth_tm.tm_year);
	birth_tm.tm_mon -= 1;
	birth_tm.tm_year -= 1900;

	std::time_t now = std::time(nullptr);
	std::tm *current_tm = std::localtime(&now);

	age = current_tm->tm_year - birth_tm.tm_year;
	if (current_tm->tm_mon < birth_tm.tm_mon ||
		(current_tm->tm_mon == birth_tm.tm_mon && current_tm->tm_mday < birth_tm.tm_mday))
	{
		age--;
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
	if (day < 1 || day > 31)
		return false;

	return true;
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
			throw InvalidDateException("Invalid date format (use DD.MM.YYYY)");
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
	os << fullName << std::endl;
	os << birthDate << std::endl;
	os << (deathDate ? deathDate : "ALIVE") << std::endl;
	os << age << std::endl;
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
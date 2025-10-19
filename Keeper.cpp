#include "Keeper.h"
#include "FamilyMember.h"
#include <iostream>
#include <stdexcept>

class FileException : public std::exception
{
private:
	char *message;

public:
	FileException(const char *msg)
	{
		message = new char[strlen(msg) + 1];
		strcpy(message, msg);
	}
	~FileException() { delete[] message; }
	const char *what() const noexcept override { return message; }
};

class MemoryException : public std::exception
{
private:
	char *message;

public:
	MemoryException(const char *msg)
	{
		message = new char[strlen(msg) + 1];
		strcpy(message, msg);
	}
	~MemoryException() { delete[] message; }
	const char *what() const noexcept override { return message; }
};

Keeper::Keeper() : size(0), capacity(10)
{
	items = new Base *[capacity];
	if (!items)
	{
		throw MemoryException("Failed to allocate memory for Keeper");
	}
	for (int i = 0; i < capacity; i++)
	{
		items[i] = nullptr;
	}
	std::cout << "Keeper: Default constructor called" << std::endl;
}

Keeper::~Keeper()
{
	for (int i = 0; i < size; i++)
	{
		delete items[i];
	}
	delete[] items;
	std::cout << "Keeper: Destructor called" << std::endl;
}

void Keeper::resize()
{
	if (size >= capacity)
	{
		int newCapacity = capacity * 2;
		Base **newItems = new Base *[newCapacity];
		if (!newItems)
		{
			throw MemoryException("Failed to resize Keeper array");
		}

		for (int i = 0; i < size; i++)
		{
			newItems[i] = items[i];
		}
		for (int i = size; i < newCapacity; i++)
		{
			newItems[i] = nullptr;
		}

		delete[] items;
		items = newItems;
		capacity = newCapacity;
	}
}

void Keeper::add(Base *item)
{
	if (!item)
		return;
	resize();
	items[size++] = item;
	std::cout << "Keeper: Added item " << item->getName() << std::endl;
}

void Keeper::remove(int index)
{
	if (index < 0 || index >= size)
		return;

	std::cout << "Keeper: Removing item " << items[index]->getName() << std::endl;

	// Clear relationships before deletion
	FamilyMember *member = dynamic_cast<FamilyMember *>(items[index]);
	if (member)
	{
		member->clearRelationships();
	}

	delete items[index];

	for (int i = index; i < size - 1; i++)
	{
		items[i] = items[i + 1];
	}
	items[--size] = nullptr;
}

void Keeper::displayAll() const
{
	if (size == 0)
	{
		std::cout << "No items in keeper." << std::endl;
		return;
	}

	std::cout << "\n=== All Family Members (" << size << ") ===" << std::endl;
	for (int i = 0; i < size; i++)
	{
		std::cout << "\n"
				  << i + 1 << ". ";
		items[i]->display();
	}
}

void Keeper::saveToFile(const char *filename) const
{
	std::ofstream file(filename);
	if (!file.is_open())
	{
		throw FileException("Cannot open file for writing");
	}

	file << size << "\n";
	for (int i = 0; i < size; i++)
	{
		items[i]->saveToFile(file);
	}
	file.close();
	std::cout << "Data saved to " << filename << " successfully!" << std::endl;
}

void Keeper::loadFromFile(const char *filename)
{
	std::ifstream file(filename);
	if (!file.is_open())
	{
		throw FileException("Cannot open file for reading");
	}

	// Clear current data
	for (int i = 0; i < size; i++)
	{
		delete items[i];
	}
	size = 0;

	int fileSize;
	file >> fileSize;
	file.ignore();

	for (int i = 0; i < fileSize; i++)
	{
		FamilyMember *member = new FamilyMember();
		member->loadFromFile(file);
		add(member);
	}
	file.close();
	std::cout << "Data loaded from " << filename << " successfully!" << std::endl;
}

Base *Keeper::getItem(int index) const
{
	if (index < 0 || index >= size)
		return nullptr;
	return items[index];
}
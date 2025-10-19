#include "Keeper.h"
#include "FamilyMember.h"
#include <iostream>

Keeper::Keeper() : size(0), capacity(10)
{
	items = new Base *[capacity];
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

	std::cout << "\n=== All Items ===" << std::endl;
	for (int i = 0; i < size; i++)
	{
		std::cout << i + 1 << ". ";
		items[i]->display();
	}
}
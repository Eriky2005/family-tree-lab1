#ifndef FAMILYMEMBER_H
#define FAMILYMEMBER_H

#include "Base.h"
#include <cstring>

class FamilyMember : public Base
{
private:
	char *fullName;
	char *birthDate;
	char *deathDate;
	int age;

	// Family relationships
	FamilyMember *father;
	FamilyMember *mother;
	FamilyMember *spouse;
	FamilyMember **children;
	int childrenCount;
	int childrenCapacity;

	void calculateAge();
	bool isValidDate(const char *date) const;
	void resizeChildren();
	bool isChild(FamilyMember *child) const;
	void updateParentChildRelationships();

public:
	// Constructors and destructor
	FamilyMember();
	FamilyMember(const char *name, const char *bDate, const char *dDate = nullptr);
	FamilyMember(const FamilyMember &other);
	~FamilyMember();

	// Operator overloading
	FamilyMember &operator=(const FamilyMember &other);

	// Get methods
	const char *getFullName() const { return fullName; }
	const char *getBirthDate() const { return birthDate; }
	const char *getDeathDate() const { return deathDate; }
	int getAge() const { return age; }
	FamilyMember *getFather() const { return father; }
	FamilyMember *getMother() const { return mother; }
	FamilyMember *getSpouse() const { return spouse; }
	int getChildrenCount() const { return childrenCount; }
	FamilyMember *getChild(int index) const;

	// Set methods
	void setFullName(const char *name);
	void setBirthDate(const char *date);
	void setDeathDate(const char *date);
	void setFather(FamilyMember *f, bool updateReverse = true);
	void setMother(FamilyMember *m, bool updateReverse = true);
	void setSpouse(FamilyMember *s, bool updateReverse = true);
	void addChild(FamilyMember *child, bool updateReverse = true);
	void removeChild(FamilyMember *child, bool updateReverse = true);
	void clearRelationships();

	// Relationship methods
	void displayRelationships() const;
	bool isRelatedTo(const FamilyMember *other) const;
	void displayDetailed() const;

	// Virtual method implementations
	void display() const override;
	void edit() override;
	void saveToFile(std::ostream &os) const override;
	void loadFromFile(std::istream &is) override;
	const char *getName() const override;
};

#endif
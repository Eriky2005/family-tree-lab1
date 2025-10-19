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

	void calculateAge();
	bool isValidDate(const char *date) const;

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

	// Set methods
	void setFullName(const char *name);
	void setBirthDate(const char *date);
	void setDeathDate(const char *date);

	// Virtual method implementations
	void display() const override;
	void edit() override;
	void saveToFile(std::ostream &os) const override;
	void loadFromFile(std::istream &is) override;
	const char *getName() const override;
};

#endif
#ifndef GENEALOGY_H
#define GENEALOGY_H

#include <vector>
#include <map>
#include <set>

#include "gedw.h"

class Object
{
private:
   std::string               id;
   
public:
   Object(std::string idd, GedRoot *root);
   ~Object();
};

class Individual;

class Family
{
private:
   std::string               id;
   Individual               *husband;
   Individual               *wife;
   std::vector<Individual *> children;

public:
   Family(std::string idd, GedRoot *root);
   ~Family();
};

class Attribute
{
private:
   std::string code;
   std::string value;

public:
   Attribute();   
   ~Attribute();   
};

class Event
{
private:
   std::string                    code;
   std::string                    value;
   std::map<std::string, Event *> events;

public:
   Event(std::string cde, std::string val, GedNonRoot *nonroot);
   ~Event();
   void print(int d);
};

class Individual
{
private:
   std::string                    id;
   std::string                    name;
   std::string                    sex;
   std::map<std::string, Event *> events;
   Family                        *parents;
   std::vector<Family *>          offspring;

public:
   Individual(std::string idd, GedRoot *root);
   ~Individual();
   //void add(Event *ev);
   void print(int d);
};

class Surname
{
private:
   std::map<std::string, Individual *> individuals;
   
public:
   Surname();
   ~Surname();
};

class Letter
{
private:
   char                             letter;
   std::map<std::string, Surname *> surnames;

public:
   Letter(char ltr);
   ~Letter();
};

class Genealogy
{
private:
   std::map<std::string, Individual *> individuals;
   std::map<std::string, Family *>     families;
   std::map<std::string, Object *>     objects;
   std::map<char, Letter *>            letters;
   
public:   
   Genealogy(GedW *gedw);
   ~Genealogy();
   void print(int d);
};

#endif

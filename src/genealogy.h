#ifndef GENEALOGY_H
#define GENEALOGY_H

#include <vector>
#include <map>
#include <set>

#include "gedw.h"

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

class Object
{
private:
   std::string                    id;
   std::map<std::string, Event *> events;
   
public:
   Object(std::string idd, GedRoot *root);
   ~Object();
   void print(int d);
};


class Individual;

class Family
{
private:
   std::string               id;
   std::map<std::string, Event *> events;
   std::string               s_husband;
   Individual               *husband;
   std::string               s_wife;
   Individual               *wife;
   std::vector<std::string>  s_children;
   std::vector<Individual *> children;
   std::vector<std::string>  s_objects;
   std::vector<Object *>     objects;

public:
   Family(std::string idd, GedRoot *root);
   ~Family();
   void print(int d);
};



class Individual
{
private:
   std::string                    id;
   std::string                    name;
   std::string                    sex;
   std::map<std::string, Event *> events;
   std::string                    s_parents;
   Family                        *parents;
   std::vector<std::string>       s_offspring;
   std::vector<Family *>          offspring;
   std::vector<std::string>       s_objects;
   std::vector<Object *>          objects;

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

#ifndef GENEALOGY_H
#define GENEALOGY_H

#include <vector>
#include <map>
#include <set>

#include "inja.hpp"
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

class Genealogy;

class Object
{
private:
   std::string                    id;
   std::map<std::string, Event *> events;
   
public:
   Object(std::string idd, GedRoot *root);
   ~Object();
   void solve_refs(Genealogy *gen);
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
   void solve_refs(Genealogy *gen);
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
   std::string get_id()
   {
      return id;
   }
   std::string get_name()
   {
      return name;
   }
   //void add(Event *ev);
   void solve_refs(Genealogy *gen);
   std::string get_givenname();
   std::string get_surname();
   void print(int d);
};

class Surname
{
private:
   static int                          ctr;
   std::string                         id;
   std::string                         name;
   std::map<std::string, Individual *> individuals;
   
public:
   Surname(std::string sr_name);
   ~Surname();
   std::string get_id()
   {
      return id;
   }
   std::string get_name()
   {
      return name;
   }
   int size()
   {
      return individuals.size();
   }
   void add(Individual *indi);
};

class Letter
{
private:
   char                             letter;
   std::map<std::string, Surname *> surnames;

public:
   Letter(char ltr);
   ~Letter();
   void add(Individual *indi);
   std::map<std::string, Surname *> get_surnames()
   {
      return surnames;
   }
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
   Individual *get_indi(std::string ref);
   Family     *get_fam(std::string ref);
   Object     *get_obje(std::string ref);
   void solve_refs();
   void sort_individuals();
   void print(int d);
   nlohmann::json to_json();
   void to_html();
};

#endif

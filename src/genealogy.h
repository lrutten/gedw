#ifndef GENEALOGY_H
#define GENEALOGY_H

#include <vector>
#include <map>
#include <set>

#include "inja.hpp"
#include "gedw.h"

class Date
{
private:
   std::string geddate; /// date in Gedcom format
   
public:
   Date(std::string gd);
   ~Date();
   std::string get_yyyymmdd();
};

class FamIndiObj;
class Place;

class Event
{
private:
   std::string                    code;
   std::string                    value;
   std::map<std::string, Event *> events;
   FamIndiObj                    *famindiobj;
   Place                         *place;
   
public:
   Event(std::string cde, std::string val, GedNonRoot *nonroot, FamIndiObj *fio);
   ~Event();
   FamIndiObj *get_famindiobj()
   {
      return famindiobj;
   }
   void print(int d);
   Event *get(std::string cde);
   Event *get(Event *evv);
   std::string get_value()
   {
      return value;
   }
   Place *get_place()
   {
      return place;
   }
   void set_place(Place *pl)
   {
      place = pl;
      if (pl == nullptr)
      {
         std::cout << "Event::set_place() arg nullptr\n";
         exit(1);
      }
   }
   nlohmann::json to_json();
};

class Object;
class Genealogy;

class FamIndiObj
{
protected:
   std::string                    id;
   std::map<std::string, Event *> events;
   //std::vector<std::string>       s_objects;
   //std::vector<Object *>          objects;

public:
   FamIndiObj(std::string idd);
   ~FamIndiObj();
   std::string get_id()
   {
      return id;
   }
   void sort_places(Genealogy *gen);
   Event *get_first_leaf(std::string cde);
   std::vector<Event *> get_all_leaf(std::string cde);
   Event *get_top(std::string cde);
   Event *get_top(Event *evv);
};


class Object : public FamIndiObj
{
private:
   //std::string                    id;
   //std::map<std::string, Event *> events;
   
public:
   Object(std::string idd, GedRoot *root);
   ~Object();
   void solve_refs(Genealogy *gen);
   void print(int d);
};


class Individual;

class Family : public FamIndiObj
{
private:
   //std::string               id;
   //std::map<std::string, Event *> events;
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



class Individual : public FamIndiObj
{
private:
   //std::string                    id;
   std::string                    name;
   std::string                    sex;
   //std::map<std::string, Event *> events;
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
   nlohmann::json to_json(bool full);
};

class Place
{
private:
   static int                     ctr;
   std::string                    id;
   std::string                    name;
   std::map<std::string, Event *> events;
   
public:
   Place(std::string sr_name);
   ~Place();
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
      return events.size();
   }
   void add(Event *ev);
   void print(int d);
   nlohmann::json to_json();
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
   std::map<std::string, Individual *> get_individuals()
   {
      return individuals;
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
   std::map<std::string, Place *>      places;
   
public:   
   Genealogy(GedW *gedw);
   ~Genealogy();
   Individual *get_indi(std::string ref);
   Family     *get_fam(std::string ref);
   Object     *get_obje(std::string ref);
   Place      *get_place(std::string name);
   std::map<char, Letter *> get_letters()
   {
      return letters;
   }
   void solve_refs();
   void sort_individuals();
   void sort_places();
   void print(int d);
   nlohmann::json to_json();
   void to_html();
};

#endif

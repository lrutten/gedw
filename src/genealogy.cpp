#include <iostream>

#include "gedw.h"
#include "genealogy.h"

std::string indent(int d)
{
   std::string indnt = "";
   for (int i=0; i<d; i++)
   {
      indnt += "   ";
   }
   return indnt;
}

Object::Object(std::string idd, GedRoot *root)
{
}

Object::~Object()
{
}

Family::Family(std::string idd, GedRoot *root)
{
}

Family::~Family()
{
}

Attribute::Attribute()
{
}

Attribute::~Attribute()
{
}

Event::Event(std::string cde, std::string val, GedNonRoot *nonroot) : code(cde), value(val)
{
   for (GedElement *el: nonroot->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "DATE")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot);
         }
         else
         if (nrt_code == "PLAC")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot);
         }
      }
   }
}

Event::~Event()
{
}

void Event::print(int d)
{
   std::cout << indent(d) << "event " << code << " " << value << "\n";

   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
}


Individual::Individual(std::string idd, GedRoot *root) : id(idd)
{
   for (GedElement *el: root->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "NAME")
         {
            name = nonroot->get_value();
         }
         else
         if (nrt_code == "SEX")
         {
            sex = nonroot->get_value();
         }
         else
         if (nrt_code == "BIRT")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot);
         }
         else
         if (nrt_code == "DEAT")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot);
         }
         else
         {
         }
      }
   }
}

Individual::~Individual()
{
}

void Individual::print(int d)
{
   std::cout << indent(d) << "indi @" << id << "@ " << name << " " << sex << "\n";
   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
}

Surname::Surname()
{
}

Surname::~Surname()
{
}

Letter::Letter(char ltr) : letter(ltr)
{
}

Letter::~Letter()
{
}

Genealogy::Genealogy(GedW *gedw)
{
   for (char letter = 'A'; letter <= 'Z'; letter++)
   {
      Letter *ltr = new Letter(letter);
      letters[letter] = ltr;
   }
   
   for (const auto &[id, root]: gedw->get_roots())
   {
      std::cout << id << "\n";
      
      if (root->get_code() == "INDI")
      {
         std::cout << "   INDI" << "\n";
         Individual *indi = new Individual(id, root);
         individuals[id] = indi;
      }
      else
      if (root->get_code() == "FAM")
      {
         std::cout << "   FAM" << "\n";
         Family *fam = new Family(id, root);
         families[id] = fam;
      }
      else
      if (root->get_code() == "OBJE")
      {
         std::cout << "   OBJE" << "\n";
         Object *obj = new Object(id, root);
         objects[id] = obj;
      }
      else
      {
         std::cout << "   ander" << "\n";
      }
      
   }
}

Genealogy::~Genealogy()
{
}

void Genealogy::print(int d)
{
   std::cout << indent(d) << "letters\n";
   for (const auto& [ch_ltr, letter]: letters)
   {
      std::cout << indent(d + 1) << ch_ltr << "\n";
   }
   
   std::cout << indent(d) << "individuals\n";
   for (const auto& [cde, indiv]: individuals)
   {
      indiv->print(d + 1);
   }
}


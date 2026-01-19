#ifndef GEDW_H
#define GEDW_H

#include <string>
#include <vector>
#include <map>

#include "textfile.h"

std::vector<std::string> split(const std::string& str);


class GedElement
{
protected:
   int         level;
   std::string code;
   std::vector<GedElement *> elements;

public:
   GedElement(int lvl, std::string cde);
   virtual ~GedElement() = 0;
   std::string get_code()
   {
      return code;
   }
   int get_level()
   {
      return level;
   }
   const std::vector<GedElement *>  &get_elements()
   {
      return elements;
   }
   void add(GedElement *el);
   virtual void print() = 0;
};

class GedRoot : public GedElement
{
private:
   std::string id;

public:
   GedRoot(int lvl, std::string idd, std::string cde);
   virtual ~GedRoot();
   std::string get_id()
   {
      return id;
   }
   virtual void print();
};

class GedNonRoot : public GedElement
{
private:
   std::string value;

public:
   GedNonRoot(int lvl, std::string cde, std::string val);
   virtual ~GedNonRoot();
   const std::string &get_value()
   {
      return value;
   }
   virtual void print();
};


class GedW
{
private:
   std::map<std::string, GedRoot *> roots;

public:
   void add(GedRoot *rt);
   void print();
   const std::map<std::string, GedRoot *> &get_roots()
   {
      return roots;
   }
};

class GedParser
{
private:
   Textfile *lines;
   int pos;

public:
   GedParser();   
   ~GedParser();
   GedW       *parse(std::string filenm);
   GedRoot    *parse_root(std::string line);
   GedNonRoot *parse_nonroot(std::string line);
   int         line_to_level();
   GedNonRoot *line_to_nonroot(std::string line);
   GedRoot    *line_to_root(std::string line);
};

#endif

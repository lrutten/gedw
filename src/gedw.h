#ifndef GEDW_H
#define GEDW_H

#include <string>
#include <vector>
#include <map>

class GedElement
{
private:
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
};

class GedNonRoot : public GedElement
{
private:
   std::string value;

public:
   GedNonRoot();
   virtual ~GedNonRoot();
};


class GedW
{
private:
   std::map<std::string, GedRoot *> roots;

public:
   void add(GedRoot *rt);
   void print();
};

class GedParser
{
private:
   int pos;

public:
   GedParser();   
   ~GedParser();
   GedW *parse(std::string filenm);
   GedNonRoot *line_to_nonroot(std::string line);
   GedRoot    *line_to_root(std::string line);
};

#endif

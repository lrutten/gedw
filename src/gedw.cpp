#include <iostream>
#include <vector>
#include <cstdlib>
#include <sstream>

#include "textfile.h"
#include "gedw.h"
#include "genealogy.h"
#include "website.h"


std::vector<std::string> split(const std::string& str)
{
   std::vector<std::string> tokens;
   std::istringstream iss(str);
   std::string token;
    
   while (iss >> token)
   {
      tokens.push_back(token);
   }
    
   return tokens;
}


GedElement::GedElement(int lvl, std::string cde) : level(lvl), code(cde)
{
}

GedElement::~GedElement()
{
}

void GedElement::add(GedElement *el)
{
   elements.push_back(el);
}


GedNonRoot::GedNonRoot(int lvl, std::string cde, std::string val) : GedElement(lvl, cde), value(val)
{
}

GedNonRoot::~GedNonRoot()
{
}

void GedNonRoot::print()
{
   std::cout << level << " " << code << " " << value << "\n";
   for (GedElement *el: elements)
   {
      el->print();
   }
}

GedRoot::GedRoot(int lvl, std::string idd, std::string cde) : GedElement(lvl, cde), id(idd)
{
}

GedRoot::~GedRoot()
{
}

void GedRoot::print()
{
   std::cout << level << " @" << id << "@ " << code << "\n";
   for (GedElement *el: elements)
   {
      el->print();
   }
}


void GedW::add(GedRoot *rt)
{
   roots[rt->get_id()] = rt;
}

void GedW::print()
{
   for (const auto& [id, root]: roots)
   {
      //std::cout << "root " << id << " " << root->get_code() << "\n";
      root->print();
   }
}

GedParser::GedParser()
{
}

GedParser::~GedParser()
{
}

int GedParser::line_to_level()
{
   std::string line = lines->get(pos);
   std::string lvl(1, line[0]);
   int level = std::atoi(lvl.c_str());
   
   return level;
}

GedNonRoot *GedParser::line_to_nonroot(std::string lin)
{
   // chop the newline
   std::string line = lin.replace(lin.end()-1, lin.end(), "");
   //std::cout << "line  " << line;
   
   std::string lvl(1, line[0]);
   int level = std::atoi(lvl.c_str());
   //std::cout << "level3 " << level << "\n";
   
   // chop level and following space
   line.erase(0, 2);
   //std::cout << "code value " << line << "\n";

   std::string code = "";   
   while (line[0] >= 'A' && line[0] <= 'Z')
   {
      code.push_back(line[0]);
      line.erase(0, 1);
      //std::cout << "erase " << line << "\n";
   }
   if (line[0] == ' ')
   {
      line.erase(0, 1);
   }
   //std::cout << "erase " << line << "\n";
   std::string value = line;
   //std::cout << "code  " << code << "\n";
   //std::cout << "value " << value << "\n";

   /*
   std::string code;
   if (parts[1][0] == '@')
   {
      code = parts[2];
      id = parts[1];
      id.erase(0, 1);
      id.erase(id.end() - 1,  id.end());
   }
   else
   {
      code = parts[1];
   }
   std::cout << "id   |" << id << "|\n";
   std::cout << "code |" << code << "|\n";
    */
   return new GedNonRoot(level, code, value);
}

GedRoot *GedParser::line_to_root(std::string lin)
{
   // chop the newline
   std::string line = lin.replace(lin.end()-1, lin.end(), "");
   //std::cout << "line  " << line;
   
   std::string lvl(1, line[0]);
   int level = std::atoi(lvl.c_str());
   //std::cout << "level2 " << level << "\n";;
   
   std::vector<std::string> parts = split(line);
   for (std::string part: parts)
   {
      //std::cout << "part |" << part << "|\n";
   }
   
   std::string id = "";
   std::string code;
   if (parts[1][0] == '@')
   {
      code = parts[2];
      id = parts[1];
      id.erase(0, 1);
      id.erase(id.end() - 1,  id.end());
   }
   else
   {
      code = parts[1];
   }
   //std::cout << "id   |" << id << "|\n";
   //std::cout << "code |" << code << "|\n";
   
   return new GedRoot(level, id, code);
}

GedNonRoot *GedParser::parse_nonroot(std::string line)
{
   //std::cout << "parse_nonroot\n";
   
   GedNonRoot *nonroot = line_to_nonroot(line);
   int nonrt_level = nonroot->get_level();
   int ch_level    = nonrt_level + 1;
   
   
   while (line_to_level() == ch_level)
   {
      GedNonRoot *nonroot_ch = parse_nonroot(lines->get(pos++));
      nonroot->add(nonroot_ch);
   }
   return nonroot;
}

GedRoot *GedParser::parse_root(std::string line)
{
   GedRoot *root = line_to_root(line);
   int rt_level = root->get_level();
   int nonrt_level = rt_level + 1;
   
   
   while (line_to_level() == nonrt_level)
   {
      GedNonRoot *nonroot = parse_nonroot(lines->get(pos++));
      root->add(nonroot);
   }
   return root;
}

GedW *GedParser::parse(std::string filenm)
{
   lines = new Textfile(filenm);
   //lines->print();

   GedW *gedcom = new GedW();
   pos = 0;
   bool stop = false;
   //for (int i=0; i<lines->size(); i++)
   //{
   while (!stop)
   {
      std::string line = lines->get(pos++);
      char char0 = line[0];
      //std::cout << "line  " << line << "\n";
      //std::cout << "level " << char0 << "\n";
      if (char0 >= '0' && char0 <= '9' && line[1] == ' ')
      {
         if (char0 == '0')
         {
            // root
            //std::cout << "line  " << line;
            GedRoot *root = parse_root(line);
            gedcom->add(root);
            //std::cout << "root code  " << root->get_code() << "\n";
            if (root->get_code() == "TRLR")
            {
               stop = true;
               std::cout << "stop\n";
            }
            else
            {
            }
         }
         else
         {
            // non-root
         }
      }
      else
      {
         std::cout << "level error in line\n";
         exit(1);
      }
   }
   delete lines;

   return gedcom;
}

class Main
{
private:

public:
   Main();
   ~Main();
   void read(std::string filenm);
};

Main::Main()
{
}

Main::~Main()
{
}

void Main::read(std::string filenm)
{
   GedParser *parser = new GedParser();
   GedW *gedcom = parser->parse(filenm);

   std::cout << "------------------print-gedcom------------------\n";
   gedcom->print();

   Genealogy *gene = new Genealogy(gedcom);
   std::cout << "------------------sort-individuals------------------\n";
   gene->sort_individuals();
   std::cout << "------------------solv-refs------------------\n";
   gene->solve_refs();
   std::cout << "------------------sort-places------------------\n";
   gene->sort_places();

   std::cout << "------------------print-genealogy------------------\n";
   gene->print(0);
   //std::cout << gene->to_json() << "\n";
   
   std::cout << "------------------to-html-------------------------\n";
   Website *web = new Website(gene);
   web->to_html();

   delete gedcom;
   delete parser;
   delete gene;
   delete web;
}


int main(int argc, char** argv)
{
   Main *mn = new Main();

   // lees lied
   if (argc >= 2)
   {
      mn->read(argv[1]);
   }
   else
   {
      mn->read("stamboom-walbers-gijsbers.ged");
      //mn->read("stamboom-alles.ged");
   }
   delete mn;

   return 0;
}

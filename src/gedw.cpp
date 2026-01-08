#include <iostream>
#include <vector>
#include <cstdlib>
#include <sstream>

#include "textfile.h"
#include "gedw.h"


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

GedNonRoot::GedNonRoot() : GedElement(1, "LEEG")
{
}

GedNonRoot::~GedNonRoot()
{
}

GedRoot::GedRoot(int lvl, std::string idd, std::string cde) : GedElement(lvl, cde), id(idd)
{
}

GedRoot::~GedRoot()
{
}


void GedW::add(GedRoot *rt)
{
   roots[rt->get_id()] = rt;
}

void GedW::print()
{
   for (const auto& [id, root]: roots)
   {
      std::cout << "root " << id << " " << root->get_code() << "\n";
   }
}

GedParser::GedParser()
{
}

GedParser::~GedParser()
{
}

GedNonRoot *GedParser::line_to_nonroot(std::string line)
{
   return new GedNonRoot();
}

GedRoot *GedParser::line_to_root(std::string lin)
{
   // chop the newline
   std::string line = lin.replace(lin.end()-1, lin.end(), "");
   //std::cout << "line  " << line;
   
   std::string lvl(1, line[0]);
   int level = std::atoi(lvl.c_str());
   std::cout << "level2 " << level << "\n";;
   
   std::vector<std::string> parts = split(line);
   for (std::string part: parts)
   {
      std::cout << "part |" << part << "|\n";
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
   std::cout << "id   |" << id << "|\n";
   std::cout << "code |" << code << "|\n";
   
   return new GedRoot(level, id, code);
}

GedW *GedParser::parse(std::string filenm)
{
   Textfile *lines = new Textfile(filenm);
   //file->print();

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
      std::cout << "level " << char0 << "\n";
      if (char0 >= '0' && char0 <= '9' && line[1] == ' ')
      {
         if (char0 == '0')
         {
            // root
            std::cout << "line  " << line;
            GedRoot *root = line_to_root(line);
            gedcom->add(root);
            std::cout << "root code  " << root->get_code() << "\n";
            if (root->get_code() == "TRLR")
            {
               stop = true;
               std::cout << "stop\n";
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

   gedcom->print();

   delete gedcom;
   delete parser;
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
   }
   delete mn;

   return 0;
}

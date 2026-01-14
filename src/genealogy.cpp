#include <iostream>
#include <tuple>

#include "inja.hpp"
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

std::string trim(std::string s)
{
   // begin
   while (s.size() > 0 && s[0] == ' ')
   {
      s.erase(0, 1);
   }
   
   // end
   while (s.size() > 0 && s[s.size() - 1] == ' ')
   {
      s.erase(s.end() - 1,  s.end());
   }
   return s;
}

Object::Object(std::string idd, GedRoot *root) : id(idd)
{
   for (GedElement *el: root->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "FILE")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot);
         }
         else
         {
            // unexpected code
            std::cout << "unexpected code for OBJE: " << nrt_code << "\n";
            exit(1);
         }
      }
   }
}

Object::~Object()
{
}

void Object::solve_refs(Genealogy *gen)
{
}

void Object::print(int d)
{
   std::cout << indent(d) << "object @" << id << "@ " << "\n";
   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
}

Family::Family(std::string idd, GedRoot *root) : id(idd)
{
   for (GedElement *el: root->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "HUSB")
         {
            s_husband = nonroot->get_value();
         }
         else
         if (nrt_code == "WIFE")
         {
            s_wife = nonroot->get_value();
         }
         else
         if (nrt_code == "MARR")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot);
         }
         else
         if (nrt_code == "DIV")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot);
         }
         else
         if (nrt_code == "CHIL")
         {
            s_children.push_back(nonroot->get_value());
         }
         else
         if (nrt_code == "OBJE")
         {
            s_objects.push_back(nonroot->get_value());
         }
         else
         {
            // unexpected code
            std::cout << "unexpected code for FAM: " << nrt_code << "\n";
            exit(1);
         }
      }
   }
}

Family::~Family()
{
}

void Family::solve_refs(Genealogy *gen)
{
   if (s_husband != "")
   {
      husband = gen->get_indi(s_husband);
   }
   else
   {
      husband = nullptr;
   }

   if (s_wife != "")
   {
      wife = gen->get_indi(s_wife);
   }
   else
   {
      wife = nullptr;
   }
   
   for (std::string chld: s_children)
   {
      children.push_back(gen->get_indi(chld));
   }

   for (std::string obj: s_objects)
   {
      objects.push_back(gen->get_obje(obj));
   }
}

void Family::print(int d)
{
   std::cout << indent(d) << "family @" << id << "@ " << "\n";
   std::cout << indent(d + 1) << "husband " << s_husband << "\n";
   std::cout << indent(d + 1) << "wife " << s_wife << "\n";

   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
   for (const auto &s_chi: s_children)
   {
      std::cout << indent(d + 1) << "child " << s_chi << "\n";
   }
   for (const auto &obj: s_objects)
   {
      std::cout << indent(d + 1) << "obj " << obj << "\n";
   }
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
         else
         if (nrt_code == "FORM")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot);
         }
         else
         if (nrt_code == "TITL")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot);
         }
         else
         if (nrt_code == "TYPE")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot);
         }
         else
         {
            // unexpected code
            std::cout << "unexpected code for Event: " << nrt_code << "\n";
            exit(1);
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
         if (nrt_code == "FAMC")
         {
            s_parents = nonroot->get_value();
         }
         else
         if (nrt_code == "FAMS")
         {
            s_offspring.push_back(nonroot->get_value());
         }
         else
         if (nrt_code == "OBJE")
         {
            s_objects.push_back(nonroot->get_value());
         }
         else
         {
            // unexpected code
            std::cout << "unexpected code for INDI: " << nrt_code << "\n";
            exit(1);
         }
      }
   }
}

Individual::~Individual()
{
}


void Individual::solve_refs(Genealogy *gen)
{
   std::cout << "s_parents " << s_parents << "\n";
   if (s_parents != "")
   {
      parents   = gen->get_fam(s_parents);
   }

   for (std::string offspr: s_offspring)
   {
      offspring.push_back(gen->get_fam(offspr));
   }

   for (std::string obj: s_objects)
   {
      objects.push_back(gen->get_obje(obj));
   }
}

std::string Individual::get_givenname()
{
   std::string full_name = trim(get_name());
      
   // strip end '/'
   full_name.erase(full_name.end() - 1, full_name.end());
      
   std::string given_name = full_name;
   int i = 0;
   while (given_name[i] != '/')
   {
      i++;
   }
   given_name.erase(i, given_name.size());
   return given_name;
}

std::string Individual::get_surname()
{
   std::string full_name = trim(get_name());
      
   // strip end '/'
   full_name.erase(full_name.end() - 1, full_name.end());
      
   std::string sur_name   = full_name;
   while (sur_name[0] != '/')
   {
      sur_name.erase(0, 1);
   }
   sur_name.erase(0, 1);
   return sur_name;
}

void Individual::print(int d)
{
   std::cout << indent(d) << "indi @" << id << "@ " << name << " " << sex << "\n";
   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
   std::cout << indent(d + 1) << "parents " << s_parents << "\n";
   for (const auto &s_off: s_offspring)
   {
      std::cout << indent(d + 1) << "offspring " << s_off << "\n";
   }
   for (const auto &obj: s_objects)
   {
      std::cout << indent(d + 1) << "obj " << obj << "\n";
   }
}

Surname::Surname()
{
}

Surname::~Surname()
{
}

void Surname::add(Individual *indi)
{
   std::string gn_name = indi->get_givenname();
   gn_name += "-";
   gn_name += indi->get_id();
   std::cout << "        add indi to surname " << gn_name << "\n";
}

Letter::Letter(char ltr) : letter(ltr)
{
}

Letter::~Letter()
{
}

void Letter::add(Individual *indi)
{
   std::string sr_name = indi->get_surname();
   if (!surnames.contains(sr_name))
   {
      surnames[sr_name] = new Surname();
      std::cout << "         add surname " << sr_name << "\n";
   }
   surnames[sr_name]->add(indi);
}

Genealogy::Genealogy(GedW *gedw)
{
   for (const auto &[id, root]: gedw->get_roots())
   {
      std::cout << id << "\n";
      
      if (id == "")
      {
         std::cout << "id empty\n";
      }

      if (root->get_code() == "INDI")
      {
         std::cout << "   INDI" << "\n";
         Individual *indi = new Individual(id, root);
         individuals[id] = indi;
      }
      else
      if (root->get_code() == "FAM")
      {
         std::cout << "   FAM " << id << "\n";
         Family *fam = new Family(id, root);
         families[id] = fam;
         std::cout << "   size " << families.size() << "\n";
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


std::string no_at(std::string rf)
{
   if (rf[0] == '@')
   {
      rf.erase(0, 1);
      rf.erase(rf.end() - 1,  rf.end());
   }
   return rf;
}

Individual *Genealogy::get_indi(std::string rf)
{
   std::string ref = no_at(rf); 
   if (individuals.contains(ref))
   {
      return individuals[ref];
   }
   else
   {
      std::cout << "individual ref |" << ref << "| not found\n";
      exit(1);
   }
}

Family *Genealogy::get_fam(std::string rf)
{
   std::string ref = no_at(rf); 
   if (families.contains(ref))
   {
      return families[no_at(ref)];
   }
   else
   {
      std::cout << "family ref |" << ref << "| not found\n";
      exit(1);
   }
}

Object *Genealogy::get_obje(std::string rf)
{
   std::string ref = no_at(rf); 
   if (objects.contains(ref))
   {
      return objects[no_at(ref)];
   }
   else
   {
      std::cout << "object ref |" << ref << "| not found\n";
      exit(1);
   }
}


void Genealogy::solve_refs()
{
   std::cout << "solve families " << families.size() << "\n";
   for (const auto& [cde, indiv]: individuals)
   {
      indiv->solve_refs(this);
   }

   std::cout << "solve families " << families.size() << "\n";
   for (const auto& [cde, fam]: families)
   {
      fam->print(1);
   }

   for (const auto& [cde, fam]: families)
   {
      if (cde == "")
      {
         std::cout << "cde empty\n";
      }
      if (fam == nullptr)
      {
         std::cout << "fam nullptr\n";
      }
      std::cout << "solve fam " << cde << "\n";
      fam->solve_refs(this);
   }

   for (const auto& [cde, obj]: objects)
   {
      obj->solve_refs(this);
   }
}

void Genealogy::sort_individuals()
{
   for (char letter = 'A'; letter <= 'Z'; letter++)
   {
      Letter *ltr = new Letter(letter);
      letters[letter] = ltr;
   }
   
   for (const auto& [cde, indiv]: individuals)
   {
      /*
      std::string full_name = trim(indiv->get_name());
      
      // strip end '/'
      full_name.erase(full_name.end() - 1, full_name.end());
      std::cout << "sort " << full_name << "\n";
      
      std::string given_name = full_name;
      std::string sur_name   = full_name;
      
      while (sur_name[0] != '/')
      {
         sur_name.erase(0, 1);
      }
      sur_name.erase(0, 1);
      std::cout << "   " << sur_name << "\n";

      int i = 0;
      while (given_name[i] != '/')
      {
         i++;
      }
      given_name.erase(i, given_name.size());
      std::cout << "   " << given_name << "\n";
       */
      std::string given_name = indiv->get_givenname();
      std::string sur_name   = indiv->get_surname();
      if (sur_name.size() > 0)
      {
         char first = std::toupper(sur_name[0]);
         std::cout << "      " << first << "\n";
         if (first >= 'A' && first <= 'Z')
         {
            Letter *ltr = letters[first];
            ltr->add(indiv);
         }
      }
      else
      {
         std::cout << "      no surname\n";
      }
   }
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

   std::cout << indent(d) << "families\n";
   for (const auto& [cde, fam]: families)
   {
      fam->print(d + 1);
   }

   std::cout << indent(d) << "objects\n";
   for (const auto& [cde, obj]: objects)
   {
      obj->print(d + 1);
   }
}

nlohmann::json Genealogy::to_json()
{
   // nlohmann::json letter_js = nlohmann::json::array();
   nlohmann::json letters_js;
   int i = 0;
   for (const auto& [ch_ltr, letter]: letters)
   {
      std::string ltr = "";
      ltr += ch_ltr;
      letters_js[i] = ltr;
      i++;
   }
   
   nlohmann::json genealogy_js;
   genealogy_js["letters"] = letters_js;

   nlohmann::json data_js;
   data_js["genealogy"] = genealogy_js;
   
   return data_js;
}


void Genealogy::to_html()
{
   std::vector<std::tuple<std::string, std::string>> menu
   {
      { "individuals_a.html", "Individuals" },
      { "places.html",        "Places" },
      { "families.html",      "Families" },
      { "surnames.html",      "Surnames" },
      { "sources.html",       "Sources" },
      { "statistics.html",    "Statistics" }
   };

   nlohmann::json menu_js;
   int i = 0;
   for (auto punt: menu)
   {
      menu_js[i][0] = get<0>(punt);
      menu_js[i][1] = get<1>(punt);
      i++;
   }
   
   std::string fn = "site/individual_a.html";
   inja::Environment env;

   
   nlohmann::json gen_js = to_json();
   nlohmann::json data;
   data["site"] = gen_js;
   data["menu"] = menu_js;

   std::cout << menu_js << "\n";

   // Or directly read a template file
   inja::Template temp = env.parse_template("./templates/bootstrap5/individuals-a.thtml");
   env.write(temp, data, fn);
}


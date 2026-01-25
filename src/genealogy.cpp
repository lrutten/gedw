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

Date::Date(std::string gd) : geddate(gd)
{
}

Date::~Date()
{
}

std::string Date::get_yyyymmdd()
{
   std::string day;
   std::string month_3ltr;
   std::string year;
   
   std::vector<std::string> parts = split(geddate);
   if (parts.size() == 1)
   {
      // only year
      return parts[0];
   }
   else
   if (parts.size() == 2)
   {
      day        = "";
      month_3ltr = parts[0];
      year       = parts[1];
   }
   else
   if (parts.size() == 3)
   {
      day        = parts[0];
      month_3ltr = parts[1];
      year       = parts[2];
   }
   
   std::string yyyymmdd = "";
   yyyymmdd += year;
   std::string month;
   if (month_3ltr == "JAN")
   {
      month = "01"; 
   }
   else
   if (month_3ltr == "FEB")
   {
      month = "02"; 
   }
   else
   if (month_3ltr == "MAR")
   {
      month = "03"; 
   }
   else
   if (month_3ltr == "APR")
   {
      month = "04"; 
   }
   else
   if (month_3ltr == "MAY")
   {
      month = "05"; 
   }
   else
   if (month_3ltr == "JUN")
   {
      month = "06"; 
   }
   else
   if (month_3ltr == "JUL")
   {
      month = "07"; 
   }
   else
   if (month_3ltr == "AUG")
   {
      month = "08"; 
   }
   else
   if (month_3ltr == "SEP")
   {
      month = "09"; 
   }
   else
   if (month_3ltr == "OCT")
   {
      month = "10"; 
   }
   else
   if (month_3ltr == "NOV")
   {
      month = "11"; 
   }
   else
   if (month_3ltr == "DEC")
   {
      month = "12"; 
   }
   else
   if (month_3ltr == "EST" || month_3ltr == "AFT" || month_3ltr == "BEF")
   {
      // return only the year
      return yyyymmdd;
   }
   else
   {
      //month = "00";
      
      std::cout << "wrong gedcom month " << parts.size() << "\n";
      std::cout << "   geddate " << geddate << "\n";
      for (std::string pa: parts)
      {
            std::cout << "      " << pa << "\n";
      }
      exit(1);
   }
   yyyymmdd += month;
   yyyymmdd += day;

   return yyyymmdd;
}

Object::Object(std::string idd, GedRoot *root) : FamIndiObj(idd)
{
   for (GedElement *el: root->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "FILE")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot, this);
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

Family::Family(std::string idd, GedRoot *root) : FamIndiObj(idd)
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
            events[nrt_code] = new Event(nrt_code, "", nonroot, this);
         }
         else
         if (nrt_code == "DIV")
         {
            events[nrt_code] = new Event(nrt_code, "", nonroot, this);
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

Event::Event(std::string cde, std::string val, GedNonRoot *nonroot, FamIndiObj *fio) : code(cde), value(val), famindiobj(fio)
{
   for (GedElement *el: nonroot->get_elements())
   {
      GedNonRoot *nonroot = dynamic_cast<GedNonRoot *>(el);
      if (nonroot != nullptr)
      {
         std::string nrt_code = nonroot->get_code();
         if (nrt_code == "DATE")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot, fio);
         }
         else
         if (nrt_code == "PLAC")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot, fio);
         }
         else
         if (nrt_code == "FORM")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot, fio);
         }
         else
         if (nrt_code == "TITL")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot, fio);
         }
         else
         if (nrt_code == "TYPE")
         {
            events[nrt_code] = new Event(nrt_code, nonroot->get_value(), nonroot, fio);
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
   std::string famindiobj_id = "";
   if (famindiobj != nullptr)
   {
      famindiobj_id = famindiobj->get_id();
   }

   std::string has_place = "";
   // plaats
   //if (place != nullptr)
   //{
   //   has_place = "Pl";
   //}
   std::cout << indent(d) << "event " << code << " " << value << " " << famindiobj_id << " " << has_place << "\n";

   for (const auto& [cde, event]: events)
   {
      event->print(d + 1);
   }
}

/**
 * Search a sub event with a given code
 * 
 * @param cde code of the event to be searched
 */ 
Event *Event::get(std::string cde)
{
   if (cde == code)
   {
      return this;
   }
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(cde);
      if (ev != nullptr)
      {
         return ev;
      }
   }
   return nullptr;
}

/**
 * Search a given sub event
 * 
 * @param evv event to be searched
 */ 
Event *Event::get(Event *evv)
{
   if (evv == this)
   {
      return this;
   }
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(evv);
      if (ev != nullptr)
      {
         return ev;
      }
   }
   return nullptr;
}

nlohmann::json Event::to_json()
{
   nlohmann::json event_js;
   Event *dte_ev = get("DATE");
   if (dte_ev != nullptr)
   {
      event_js["date"] = dte_ev->get_value();
   }
   Event *place_ev = get("PLAC");
   if (place_ev != nullptr)
   {
      //event_js["place"] = place_ev->get_value();

      //plaats
      if (place_ev->get_place() != nullptr)
      {
         event_js["place"] = place_ev->get_place()->to_json();
      }
      else
      {
         //event_js["place"] = place_ev->get_place()->to_json();
         std::cout << "Event::place nullptr\n";
         exit(1);
      }
   }
   
   return event_js;
}




FamIndiObj::FamIndiObj(std::string idd) : id(idd)
{
}

FamIndiObj::~FamIndiObj()
{
}

/**
 * Return the first leaf event with cde
 */
Event *FamIndiObj::get_first_leaf(std::string cde)
{
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(cde);
      if (ev != nullptr)
      {
         return ev;
      }
   }
   return nullptr;
}

/**
 * Return the first leaf event with cde
 */
std::vector<Event *> FamIndiObj::get_all_leaf(std::string cde)
{
   std::vector<Event *> all;   
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(cde);
      if (ev != nullptr)
      {
          all.push_back(ev);
      }
   }
   return all;
}

/**
 * Return the top event with cde
 */
Event *FamIndiObj::get_top(std::string cde)
{
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(cde);
      if (ev != nullptr)
      {
         return event;
      }
   }
   return nullptr;
}


/**
 * Return the top event of the given event
 */
Event *FamIndiObj::get_top(Event *evv)
{
   for (const auto& [cdde, event]: events)
   {
      Event *ev = event->get(evv);
      if (evv == ev)
      {
         return event;
      }
   }
   return nullptr;
}

/*
void FamIndiObj::sort_places(Genealogy *gen)
{
   Event *place_ev_leaf = get_leaf("PLAC");
   if (place_ev_leaf != nullptr)
   {
      Place *place        = gen->get_place(place_ev_leaf->get_value());
      assert(place != nullptr);
      // plaats
      //place_ev_leaf->set_place(place);
      
      Event *place_ev_top = get_top("PLAC");
      place->add(place_ev_top);
      // plaats
      //place_ev_top->set_place(place);
   }
}
 */

void FamIndiObj::sort_places(Genealogy *gen)
{
   std::vector<Event *> ev_leafs = get_all_leaf("PLAC");
   for (Event *place_ev_leaf: ev_leafs)
   {
      Place *place = gen->get_place(place_ev_leaf->get_value());
      assert(place != nullptr);
      // plaats
      place_ev_leaf->set_place(place);
      
      Event *place_ev_top = get_top(place_ev_leaf);
      assert(place_ev_top != nullptr);
      place->add(place_ev_top);
      // plaats
      //place_ev_top->set_place(place);
   }
}


Individual::Individual(std::string idd, GedRoot *root) : FamIndiObj(idd)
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
            Event *ev = new Event(nrt_code, "", nonroot, this);
            events[nrt_code] = ev;
         }
         else
         if (nrt_code == "DEAT")
         {
            Event *ev = new Event(nrt_code, "", nonroot, this);
            events[nrt_code] = ev;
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

nlohmann::json Individual::to_json(bool full)
{
   nlohmann::json indiv_js;
   indiv_js["id"]     = id;
   indiv_js["gnname"] = get_givenname();
   indiv_js["srname"] = get_surname();
   indiv_js["sex"]    = sex;

   Event *ev_birth = get_top("BIRT");
   if (ev_birth != nullptr)
   {
      nlohmann::json birth_js = ev_birth->to_json();
      indiv_js["birth"] = birth_js;
   }

   Event *ev_death = get_top("DEAT");
   if (ev_death != nullptr)
   {
      nlohmann::json death_js = ev_death->to_json();
      indiv_js["death"] = death_js;
   }
   return indiv_js;
}

int Place::ctr = 0;

Place::Place(std::string pl_name) : name(pl_name)
{
   ctr++;
   id = "pl";
   id += std::to_string(ctr);
}

Place::~Place()
{
}

void Place::add(Event *ev)
{
   Event *ev_date = ev->get("DATE");
   if (ev_date != nullptr)
   {
      Date *date = new Date(ev_date->get_value());
      
      std::cout << "        add event to place " << date->get_yyyymmdd() << "\n";
      events[date->get_yyyymmdd()] = ev;
      delete date;
   }
   else
   {
      std::cout << "        add event to place nodate\n";
      events["nodate"] = ev;
   }
}

void Place::print(int d)
{
   std::cout << indent(d) << "place " << id << " " << name << "\n";

   for (const auto &[cde, event]: events)
   {
      event->print(d + 1);
   }
}

nlohmann::json Place::to_json()
{
   nlohmann::json place_js;
   place_js["id"] = id;
   place_js["name"] = name;
   
   return place_js;
}


int Surname::ctr = 0;

Surname::Surname(std::string sr_name) : name(sr_name)
{
   ctr++;
   id = "sr";
   id += std::to_string(ctr);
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
   individuals[gn_name] = indi;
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
      surnames[sr_name] = new Surname(sr_name);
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

Place *Genealogy::get_place(std::string name)
{
   if (places.contains(name))
   {
      return places[name];
   }
   else
   {
      Place *place = new Place(name);
      places[name] = place;
      return place;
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
   char sym = '#';
   Letter *ltr_sym = new Letter(sym);
   letters[sym] = ltr_sym;
   
   for (const auto& [cde, indiv]: individuals)
   {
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
         else
         {
            ltr_sym->add(indiv);
         }
      }
      else
      {
         std::cout << "      no surname\n";
         ltr_sym->add(indiv);
      }
   }
}

void Genealogy::sort_places()
{
   for (const auto& [cde, indiv]: individuals)
   {
      indiv->sort_places(this);
   }
   for (const auto& [cde, fam]: families)
   {
      fam->sort_places(this);
   }
}

void Genealogy::print(int d)
{
   std::cout << "---------------print----------------------\n";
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

   std::cout << indent(d) << "places\n";
   for (const auto& [cde, plac]: places)
   {
      plac->print(d + 1);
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
      ltr += tolower(ch_ltr);
      nlohmann::json letter_js;
      letter_js["letter"] = ltr;
      
      std::string ltr_up = "";
      ltr_up += toupper(ch_ltr);
      letter_js["letter_up"] = ltr_up;
      
      int j = 0;
      // make an empty array
      letter_js["surnames"] = nlohmann::json::array(); 
      for (const auto& [s_srnm, srnm]: letter->get_surnames())
      {
         nlohmann::json sn_js = nlohmann::json::object();
         sn_js["id"]   = srnm->get_id();
         sn_js["name"] = srnm->get_name();
         sn_js["size"] = srnm->size();
         sn_js["individuals"] = nlohmann::json::array(); 
         nlohmann::json indivs_js;
         int k = 0;
         for (const auto& [id, indiv]: srnm->get_individuals())
         {
            sn_js["individuals"][k] = indiv->to_json(true);
            k++;
         }
         
         letter_js["surnames"][j] = sn_js; 
         j++;
      }

      letters_js[i] = letter_js;
      i++;
   }

   /*
   nlohmann::json indivs_js;
   int k = 0;
   for (const auto& [id, indiv]: individuals)
   {
      indivs_js[k] = indiv->to_json(true);
      k++;
   }
    */
   
   nlohmann::json genealogy_js;
   genealogy_js["letters"] = letters_js;
   //genealogy_js["individuals"] = indivs_js;

   //nlohmann::json data_js;
   //data_js["genealogy"] = genealogy_js;
   
   //return data_js;
   return genealogy_js;
}



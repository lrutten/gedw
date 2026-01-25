#include <string>
#include <vector>
#include <iostream>
#include <tuple>

#include "inja.hpp"
#include "gedw.h"
#include "genealogy.h"
#include "website.h"


Website::Website(Genealogy *gen) : genealogy(gen)
{
}

Website::~Website()
{
}

nlohmann::json Website::make_menu()
{
   std::vector<std::tuple<std::string, std::string>> menu
   {
      { "individuals_a", "Individuals" },
      { "places",        "Places" },
      { "families",      "Families" },
      { "surnames",      "Surnames" },
      { "sources",       "Sources" },
      { "statistics",    "Statistics" }
   };

   nlohmann::json menu_js;
   int i = 0;
   for (auto punt: menu)
   {
      menu_js[i][0] = get<0>(punt); // menu link
      menu_js[i][1] = get<1>(punt); // menu text
      i++;
   }

   return menu_js;
}

void Website::to_html_surnames()
{
   nlohmann::json gen_js = genealogy->to_json();
   nlohmann::json data;
   data["genealogy"] = gen_js;
   data["menu"] = make_menu();

   std::cout << "-<--------------------------\n";
   std::cout << data << "\n";
   std::cout << "->--------------------------\n";

   // read a template file
   std::string fn = "site/surnames.html";
   inja::Environment env;

   // The type of args is vector of json*
   std::string current_menu = "surnames";
   env.add_callback("isactive_menu", 1, [current_menu](inja::Arguments &args)
   {
      std::string item = args.at(0)->get<std::string>();
      std::cout << "isactive " << item << "\n";
      if (item == current_menu)
      {
         std::cout << "   true\n";
         return true;
      }
      else
      {
         std::cout << "   false\n";
         return false;
      }
   });
    
   env.add_callback("log", 1, [](inja::Arguments &args)
   {
      std::string msg = args.at(0)->get<std::string>();
      std::cout << "log " << msg << "\n";
      return true;
   });

   inja::Template temp = env.parse_template("./templates/bootstrap5/surnames.thtml");
   env.write(temp, data, fn);
}


void Website::to_html_individuals()
{
   nlohmann::json gen_js = genealogy->to_json();
   
   
   for (const auto& [ch_ltr, letter]: genealogy->get_letters())
   {
      nlohmann::json data;
      data["genealogy"] = gen_js;
      data["menu"] = make_menu();

      std::cout << "-<--------------------------\n";
      std::cout << data << "\n";
      std::cout << "->--------------------------\n";

      inja::Environment env;
      
      // The type of args is vector of json*
      std::string current_menu = "individuals_a";
      env.add_callback("isactive_menu", 1, [current_menu](inja::Arguments &args)
      {
         std::string item = args.at(0)->get<std::string>();
         std::cout << "isactive " << item << "\n";
         if (item == current_menu)
         {
            std::cout << "   true\n";
            return true;
         }
         else
         {
            std::cout << "   false\n";
            return false;
         }
      });
      
      // The type of args is vector of json*
      std::string current = "";
      current += toupper(ch_ltr);
      env.add_callback("isactive", 1, [current](inja::Arguments &args)
      {
         std::string item = args.at(0)->get<std::string>();
         std::cout << "isactive " << item << "\n";
         if (item == current)
         {
            std::cout << "   true\n";
            return true;
         }
         else
         {
            std::cout << "   false\n";
            return false;
         }
      });
    
      env.add_callback("log", 1, [](inja::Arguments &args)
      {
         std::string msg = args.at(0)->get<std::string>();
         std::cout << "log " << msg << "\n";
         return true;
      });

      char chr_letter_low = std::tolower(ch_ltr);
      std::string fn = "site/individuals_";
      if (ch_ltr == '#')
      {
         fn += "symbol";
      }
      else
      {
         fn += chr_letter_low;
      }
      fn += ".html";
      inja::Template temp = env.parse_template("./templates/bootstrap5/individuals.thtml");
      env.write(temp, data, fn);
   }
}



void Website::to_html()
{
   to_html_surnames();
   to_html_individuals();
}


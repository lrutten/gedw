#ifndef WEBSITE_H
#define WEBSITE_H

#include "gedw.h"
#include "genealogy.h"

class Website
{
private:
   Genealogy *genealogy;

public:
   Website(Genealogy *gen);
   ~Website();
   void to_html();
   nlohmann::json make_menu();

};

#endif

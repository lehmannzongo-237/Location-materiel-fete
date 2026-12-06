#pragma once
#include "Article.h"


struct Reservation {
    int id;
    Article* article;   
    int quantite;
    int debut;          
    int fin;            
    int caution;
    bool retournee;
};
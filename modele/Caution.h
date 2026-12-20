#pragma once

inline int RetenueRetard(int joursRetard, int penaliteParJour)
{
    return joursRetard > 0 ? joursRetard * penaliteParJour : 0;
}

inline int CautionRendue(int caution, int retenueTotale)
{
    int reste = caution - retenueTotale;
    return reste > 0 ? reste : 0;
}

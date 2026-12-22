#include <cstdio>
#include "../modele/Planning.h"
#include "../modele/ArticleUnite.h"
#include "../modele/ArticleLot.h"
#include "../modele/ArticleConsommable.h"

static int g_reussies = 0;
static int g_total = 0;

static void verifier(const char* etape, long attendu, long obtenu)
{
    ++g_total;
    if (attendu == obtenu) {
        ++g_reussies;
        std::printf("[OK]    %s\n", etape);
    } else {
        std::printf("[ECHEC] %s : attendu %ld, obtenu %ld\n", etape, attendu, obtenu);
    }
}

int main()
{
    Planning p;
    
    Article* chaises = p.ajouterArticle(new ArticleUnite("Chaise", 50));
    Article* tables = p.ajouterArticle(new ArticleUnite("Table", 10));
    ArticleLot* baches = new ArticleLot("Bache", 5, 4);
    p.ajouterArticle(baches);
    Article* gobelets = p.ajouterArticle(new ArticleConsommable("Gobelet", 100));
    verifier("1. quatre articles crees", 4, p.nombreArticles());
for (int i = 0; i < p.nombreArticles(); ++i) {
        const Article* a = p.article(i);
        std::printf("Article %d : %s, stock %d\n", i, a->nom().c_str(), a->stockTotal());
    }
    ResultatReservation r1 = p.reserver(chaises, 20, 10, 12);
    verifier("2. 20 chaises accordees", 20, r1.accordee);
    verifier("2. reste 30 chaises sur 10-12", 30, p.disponible(chaises, 10, 12));

    ResultatReservation r2 = p.reserver(chaises, 40, 11, 13);
    verifier("3. accordees (partiel)", 30, r2.accordee);
    verifier("3. manquantes", 10, r2.manquant);

    verifier("4. dispo 10-13 = jour le plus charge", 0, p.disponible(chaises, 10, 13));
    verifier("4. dispo du seul jour 10", 30, p.disponible(chaises, 10, 10));

    p.annuler(r1.id);
    verifier("5. dispo 10-13 apres annulation", 20, p.disponible(chaises, 10, 13));
    verifier("5. une reservation restante", 1, p.nombreReservations());

    ResultatReservation r3 = p.reserver(baches, 2, 10, 12);
    verifier("6. lots de baches restants", 3, p.disponible(baches, 10, 12));
    verifier("6. pieces louees (2 lots x 4)", 8, r3.accordee * baches->piecesParLot());
    
    p.vendre(gobelets, 30);
    verifier("7. gobelets restants", 70, gobelets->stockTotal());
    verifier("7. vente refusee si trop grande", 0, p.vendre(gobelets, 500) ? 1 : 0);

    ResultatReservation r4 = p.reserver(tables, 3, 20, 21, 150);
    verifier("8. caution rendue sans retenue", 150, p.retourner(r4.id, 0));
    ResultatReservation r5 = p.reserver(tables, 1, 22, 22, 150);
    verifier("8. caution rendue avec casse de 40", 110, p.retourner(r5.id, 40));

    verifier("9. occupation chaises jour 10", 0, p.occupation(chaises, 10));
    verifier("9. occupation chaises jour 11", 30, p.occupation(chaises, 11));
    
    verifier("9. articles() liste les 4 articles", 4, (long)p.articles().size());
    verifier("9. reservations() liste les 4 reservations", 4, (long)p.reservations().size());
    verifier("9. premier article = Chaise", 1, p.articles()[0]->nom() == "Chaise" ? 1 : 0);
    std::vector<int> mois = p.occupationDuMois(chaises, 10, 5);
    verifier("9. occupationDuMois : 5 jours", 5, (long)mois.size());
    verifier("9. occupationDuMois : jour 10", 0, mois[0]);
    verifier("9. occupationDuMois : jour 11", 30, mois[1]);
    verifier("9. occupationDuMois : jour 14", 0, mois[4]);

    p.annuler(r2.id); p.annuler(r3.id); p.annuler(r4.id); p.annuler(r5.id);
    verifier("10. plus aucune reservation", 0, p.nombreReservations());
    
    ResultatReservation r6 = p.reserver(tables, 2, 30, 31, 100);
    ResultatRetour retard = p.enregistrerRetour(r6.id, 33, 25, 10);   
    verifier("11. retour en retard : jours de retard", 2, retard.joursRetard);
    verifier("11. retour en retard : retenue totale", 45, retard.retenueTotale);
    verifier("11. retour en retard : caution rendue", 55, retard.cautionRendue);
    ResultatReservation r7 = p.reserver(tables, 1, 40, 41, 80);
    ResultatRetour aTemps = p.enregistrerRetour(r7.id, 41, 0, 10);    
    verifier("11. retour a temps : caution rendue", 80, aTemps.cautionRendue);
    ResultatRetour inconnu = p.enregistrerRetour(9999, 50, 0, 10);
    verifier("11. retour inconnu : non trouve", 0, inconnu.trouve ? 1 : 0);
    p.annuler(r6.id); p.annuler(r7.id);
    verifier("11. plus aucune reservation apres les retours", 0, p.nombreReservations());

    std::printf("\n%d verifications sur %d reussies\n", g_reussies, g_total);
    ResultatReservation r8 = p.reserver(tables, 1, 50, 51, 60);
    p.enregistrerRetour(r8.id, 51, 0, 10);
    verifier("12. second retour refuse", 0, p.enregistrerRetour(r8.id, 51, 0, 10).trouve ? 1 : 0);
    verifier("12. caution pas rendue deux fois", -1, p.retourner(r8.id, 0));
    p.annuler(r8.id);

    std::vector<Manque> manques = p.reserverCommande(
        {{chaises, 80}, {tables, 4}, {gobelets, 100}}, 60, 61);
    verifier("13. deux articles manquent", 2, (long)manques.size());
    for (const Manque& m : manques)
        std::printf("Il manque %d %s\n", m.quantite, m.article.c_str());
    verifier("13. tables accordees", 6, p.disponible(tables, 60, 61));
    return (g_reussies == g_total) ? 0 : 1;
};

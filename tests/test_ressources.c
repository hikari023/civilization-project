#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "core/types.h"
#include "core/ressources.h"


void test_get_terrain_yield() {
    TileYield y;

    y = get_terrain_yield(TERRAIN_PLAINE);
    assert(y.food == 2 && y.production == 1 && y.gold == 0 && y.science == 0);

    y = get_terrain_yield(TERRAIN_FORET);
    assert(y.food == 1 && y.production == 2 && y.gold == 0 && y.science == 0);

    y = get_terrain_yield(TERRAIN_MONTAGNE);
    assert(y.food == 0 && y.production == 3 && y.gold == 0 && y.science == 1);

    y = get_terrain_yield(TERRAIN_EAU);
    assert(y.food == 1 && y.production == 0 && y.gold == 1 && y.science == 0);

    y = get_terrain_yield(TERRAIN_DESERT);
    assert(y.food == 0 && y.production == 0 && y.gold == 1 && y.science == 0);

    printf("test_get_terrain_yield : SUCCES\n");
}


void test_chebyshev_distance() {
    // 1. Distance sur le même point
    assert(get_chebyshev_distance(0, 0, 0, 0) == 0);

    // 2. Mouvement en ligne droite 
    assert(get_chebyshev_distance(2, 2, 2, 5) == 3);

    // 3. Mouvement en diagonale parfaite
    assert(get_chebyshev_distance(0, 0, 4, 4) == 4);

    // 4. Mouvement en diagonale inégale 
    assert(get_chebyshev_distance(1, 1, 4, 2) == 3);

    printf("test_chebyshev_distance : SUCCES\n");
}

void test_get_tile_owner(){
    // mise en place
    Map test_map;
    test_map.width = 10;
    test_map.height = 10;
    test_map.tiles = malloc(10 * sizeof(Tile*));
    for(int y = 0; y < 10; y++) {
        test_map.tiles[y] = malloc(10 * sizeof(Tile));
        for(int x = 0; x < 10; x++) {
            test_map.tiles[y][x].city = NULL;
        }
    }

    // Création de 3 villes de test avec des ID et populations différentes
    City city_small = { .id = 1, .x = 2, .y = 2, .population = 5 };  // Rayon 1
    City city_big1  = { .id = 5, .x = 7, .y = 2, .population = 15 }; // Rayon 2
    City city_big2  = { .id = 2, .x = 7, .y = 6, .population = 15 }; // Rayon 2

    // Placement sur la fausse carte 
    test_map.tiles[2][2].city = &city_small;
    test_map.tiles[2][7].city = &city_big1;
    test_map.tiles[6][7].city = &city_big2;


    // test limite rayon
    // La case (3,2) est à distance 1 de city_small (qui a un rayon de 1) -> Succès
    assert(get_tile_owner(3, 2, &test_map) == &city_small); 
    // La case (4,2) est à distance 2 de city_small -> Échec (hors rayon)
    assert(get_tile_owner(4, 2, &test_map) == NULL);        

    // test conflit de distance 
    // La case (7,3) est à distance 1 de city_big1, mais distance 3 de city_big2.
    assert(get_tile_owner(7, 3, &test_map) == &city_big1);

    // test égalité parfaite
    // La case (7,4) est à distance 2 de city_big1 ET à distance 2 de city_big2.

    assert(get_tile_owner(7, 4, &test_map) == &city_big2);

    printf("test_get_tile_owner : SUCCES\n");

    // 3. nettoyage
    for(int y = 0; y < 10; y++){
        free( test_map.tiles[y]);
    }
    free(test_map.tiles);

}

void test_found_city() {
   
    
    // Création d'une petite carte 10x10
    Map test_map;
    test_map.width = 10;
    test_map.height = 10;
    
    // Allocation de la grille de tuiles 
    test_map.tiles = malloc(10 * sizeof(Tile*));
    for(int y = 0; y < 10; y++) {
        test_map.tiles[y] = malloc(10 * sizeof(Tile));
        for(int x = 0; x < 10; x++) {
            test_map.tiles[y][x].type = TERRAIN_PLAINE; // Tout est plat
            test_map.tiles[y][x].city = NULL;
            test_map.tiles[y][x].unit = NULL;
        }
    }

    // Faux joueur et compteur
    Player p1;
    int city_counter = 0;

    // Faux colon placé au milieu (x=5, y=5)
    Unit* colon1 = malloc(sizeof(Unit));
    colon1->type = UNIT_SETTLER;
    colon1->x = 5;
    colon1->y = 5;
    colon1->owner = &p1;

    //phase de tests
    // Test Fondation réussie
    int result1 = found_city(colon1, &test_map, &city_counter);
    
    assert(result1 == 1);                                // La fonction doit renvoyer 1 (succès)
    assert(test_map.tiles[5][5].city != NULL);           // Une ville doit exister sur la case
    assert(test_map.tiles[5][5].city->population == 1);  // Elle doit avoir 1 de pop
    assert(test_map.tiles[5][5].unit == NULL);           // Le colon doit avoir disparu (free)
    assert(city_counter == 1);                           // Le compteur a dû monter à 1

    // Test Fondation impossible (Trop proche)
    // On crée un deuxième colon juste à côté (x=6, y=5)
    Unit* colon2 = malloc(sizeof(Unit));
    colon2->type = UNIT_SETTLER;
    colon2->x = 6;
    colon2->y = 5;
    colon2->owner = &p1;

    int result2 = found_city(colon2, &test_map, &city_counter);
    
    assert(result2 == 0);                                // La fonction doit renvoyer 0 (échec)
    assert(test_map.tiles[5][6].city == NULL);           // La ville n'a pas dû apparaître
    assert(city_counter == 1);                           // Le compteur ne doit pas bouger

    printf("test_found_city : SUCCES\n");

    // nettoyage mémoire
    
    free(colon2); 
    
    free(test_map.tiles[5][5].city);
    
    for(int y = 0; y < 10; y++) {
        free(test_map.tiles[y]);
    }
    free(test_map.tiles);
}



void test_process_city_resources() {
    
    Map test_map;
    test_map.width = 5;
    test_map.height = 5;
    test_map.tiles = malloc(5 * sizeof(Tile*));
    for(int y = 0; y < 5; y++) {
        test_map.tiles[y] = malloc(5 * sizeof(Tile));
        for(int x = 0; x < 5; x++) {
            test_map.tiles[y][x].type = TERRAIN_PLAINE; 
            test_map.tiles[y][x].city = NULL;
            test_map.tiles[y][x].unit = NULL;
        }
    }

    Player p1 = { .gold = 0, .science = 0 };
    
    City test_city = {
        .x = 2, .y = 2, 
        .population = 1, 
        .food_stored = 0, 
        .production_stored = 0,
        .owner = &p1,
        .has_granary = 0, .has_workshop = 0, .has_library = 0, .has_market = 0
    };
    
    // On place la ville sur la carte
    test_map.tiles[2][2].city = &test_city;

    // 2. ACTION
    process_city_resources(&test_city, &test_map);


    // Une ville de pop 1 => rayon de 1 ( carré de 3x3 = 9 cases)
    // 9 cases de Plaine = 18 Nourriture et 9 Production.
    // La ville consomme (pop * 2) = 2 Nourriture.
    // Résultat attendu : 16 Nourriture stockée, 9 Production stockée.
    assert(test_city.food_stored == 16);
    assert(test_city.production_stored == 9);
    
    // Test des bonus de bâtiments avec un grenier (+3 food)
    test_city.has_granary = 1;
    process_city_resources(&test_city, &test_map);
    // Ancienne réserve (16) + nouvelle récolte (18) + bonus grenier (3) - conso (2) = 35
    assert(test_city.food_stored == 35);

    printf("test_process_city_resources : SUCCES\n");

    // nettoyage
    for(int y = 0; y < 5; y++) free(test_map.tiles[y]);
    free(test_map.tiles);
}


void test_process_city_growth() {
    // juste une case suffit
    Map test_map;
    test_map.width = 1;
    test_map.height = 1;
    test_map.tiles = malloc(sizeof(Tile*));
    test_map.tiles[0] = malloc(sizeof(Tile));
    test_map.tiles[0][0].city = NULL;

    City test_city = {
        .x = 0, .y = 0,
        .population = 1, 
        .hp = 10,
        .has_granary = 0, .has_wall = 0
    };
    test_map.tiles[0][0].city = &test_city;

    // TEST CROISSANCE 
    // Le seuil pour pop 1 est : 20 + (10 * 1) = 30.
    test_city.food_stored = 35; // On met assez de nourriture
    
    process_city_growth(&test_city, &test_map);
    
    assert(test_city.population == 2);   // La pop a dû augmenter
    assert(test_city.food_stored == 0);  // Le stock doit être vidé
    assert(test_city.hp == 20);          // Les PV max passent à 20 (10 * 2)

    // TEST FAMINE
    test_city.food_stored = -5; // Dette de nourriture
    
    process_city_growth(&test_city, &test_map);
    
    assert(test_city.population == 1);   // La pop redescend à 1
    assert(test_city.food_stored == 0);  // La dette est épongée
    assert(test_city.hp == 10);          // Les PV max retombent à 10

    printf("test_process_city_growth : SUCCES\n");

    // nettoyage
    free(test_map.tiles[0]);
    free(test_map.tiles);
}



void test_process_player_gold() {
    // carte 1x1
    Map test_map;
    test_map.width = 1;
    test_map.height = 1;
    test_map.tiles = malloc(sizeof(Tile*));
    test_map.tiles[0] = malloc(sizeof(Tile));
    test_map.tiles[0][0].city = NULL;
    test_map.tiles[0][0].unit = NULL;

    Player p1 = { .gold = 5 }; // Le joueur commence avec 5 d'or
    
    // ville avec Grenier (1 or d'entretien)
    City test_city = { 
        .owner = &p1, 
        .production_stored = 10, 
        .has_granary = 1, .has_workshop = 0, .has_library = 0, 
        .has_market = 0, .has_barrack = 0, .has_wall = 0 
    };
    test_map.tiles[0][0].city = &test_city;
    
    // On ajoute un Guerrier (1 or d'entretien)
    Unit test_unit = { .owner = &p1, .type = UNIT_WARRIOR, .x = 0, .y = 0 };
    test_map.tiles[0][0].unit = &test_unit;

    // Entretien normal
    process_player_gold(&p1, &test_map);
    // 5 Or - (1 pour grenier + 1 pour guerrier) = 3 Or restants
    assert(p1.gold == 3);

    // Banqueroute
    p1.gold = -5; // joueur à découvert
    process_player_gold(&p1, &test_map);
    // L'unité est supprimée.
    assert(test_map.tiles[0][0].unit == NULL);

    // Grève Ouvrière
    // joueur à découvert et sans unités
    process_player_gold(&p1, &test_map);
    // production divisée par 2
    assert(test_city.production_stored == 5);

    printf("test_process_player_gold : SUCCES\n");

    // nettoyage
    free(test_map.tiles[0]);
    free(test_map.tiles);
}


void test_process_city_production() {
    // map taille 1x1
    Map test_map;
    test_map.width = 1;
    test_map.height = 1;
    test_map.tiles = malloc(sizeof(Tile*));
    test_map.tiles[0] = malloc(sizeof(Tile));
    test_map.tiles[0][0].unit = NULL;

    Player p1;
    City test_city = {
        .x = 0, .y = 0,
        .owner = &p1,
        .production_stored = 0,
        .current_project = PROJECT_NONE,
        .has_granary = 0,
        .hp = 10
    };
    test_map.tiles[0][0].city = &test_city;

    // Production insuffisante
    test_city.current_project = PROJECT_GRANARY; // Coûte 30
    test_city.production_stored = 20;            // On n'a que 20
    
    process_city_production(&test_city, &test_map);
    
    assert(test_city.has_granary == 0);               // Pas encore construit
    assert(test_city.production_stored == 20);        // La prod n'est pas perdue
    assert(test_city.current_project == PROJECT_GRANARY); // Le projet continue

    // Achèvement d'un bâtiment
    test_city.production_stored = 35; // On dépasse les 30 requis
    
    process_city_production(&test_city, &test_map);
    
    assert(test_city.has_granary == 1);               // Grenier construit
    assert(test_city.production_stored == 5);         // Production restante
    assert(test_city.current_project == PROJECT_NONE); // La file d'attente est vide

    // Achèvement d'une unité
    test_city.current_project = PROJECT_WARRIOR; // Coûte 40
    test_city.production_stored = 40;
    
    process_city_production(&test_city, &test_map);
    
    assert(test_map.tiles[0][0].unit != NULL);               // Une unité est sur la case
    assert(test_map.tiles[0][0].unit->type == UNIT_WARRIOR); // C'est bien un guerrier
    assert(test_city.production_stored == 0);                // Prod vidée
    assert(test_city.current_project == PROJECT_NONE);       // File vide

    printf("test_process_city_production : SUCCES\n");

    // nettoyage
    // La fonction a fait un malloc pour créer le guerrier. 
    
    free(test_map.tiles[0][0].unit); 
    free(test_map.tiles[0]);
    free(test_map.tiles);
}
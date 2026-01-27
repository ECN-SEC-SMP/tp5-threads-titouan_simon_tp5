#include <iostream>           
#include <thread>             
#include "Semaphore.hpp"

int ressourcePartagee;

Semaphore exmut(1);
Semaphore exec(1);


void lecteur(int numLecteur){
  exec.P(1);
  for (int i = 0; i < 4; i++){
    std::cout << "Lecteur n° " << numLecteur << " en cours " << endl;
    this_thread::sleep_for(chrono::milliseconds(rand() % 20000) );
    exmut.P(1);
    std::cout << "        Valeur lue = " << ressourcePartagee << "  " << endl;
    exmut.V(1);
  }
  exec.V(1);
}

void ecrivain(int numEcrivain){
  exec.P(1);
  int x;
  for (int i = 0; i < 4; i++){
    exmut.P(1);
    std::cout << "Ecrivain n° " << numEcrivain << " en cours " << endl;
    x = ressourcePartagee;
    this_thread::sleep_for(chrono::milliseconds(rand() % 20000) );
    std::cout << "valeur à incrémenter de la ressourcePartagee = " << x << "  " << endl;
    ressourcePartagee = x+1 ;
    exmut.V(1);
  }
  exec.V(1);
}

int main() {

  const int nbr = 8;
  std::thread r[nbr];
  std::thread w[nbr];
  int ressourcePartagee = 0;

  for (int i = 1; i < nbr; i++){
    r[i] = std::thread(lecteur, -i);
    w[i] = std::thread(ecrivain, i);
  }
// Join des threads 
  for (int i = 1; i < nbr; i++) {
  r[i].join(); 
  w[i].join();   
  }
  return 0;
}

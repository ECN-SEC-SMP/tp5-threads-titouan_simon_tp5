#ifndef CONTROLEUR_HPP
#define CONTROLEUR_HPP

#include <iostream>

using namespace std; 

class Controleur {
  public:
    Controleur (int valeur_initiale) : 
    val(valeur_initiale), nbTrains(0), sens(0)
    {
    }
    
    bool controlinEnB(int numero) { 
        if (sens == 1) return false;
        sens = 2; 
        nbTrains++;
        return true;
    }  

    bool controlinEnA(int numero) { 
        if (sens == 2) return false;

        sens = 1; 
        nbTrains++;
        return true;
    }  


    bool controloutEnB(int numero){ 
      nbTrains--;
      if (nbTrains == 0) sens = 0;
      return true;
    }


    bool controloutEnA(int numero){ 
      nbTrains--;
      if (nbTrains == 0) sens = 0;
      return true;
    }

  private:
    int val;
    int nbTrains; 
    int sens;    
};

#endif //CONTROLEUR_HPP
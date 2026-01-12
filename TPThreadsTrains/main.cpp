#include <iostream>           
#include <thread>             
#include <mutex>              
#include <condition_variable> 
#include "Controleur.hpp" 

using namespace std;

std::mutex mtx;       
std::mutex printMtx;      
std::condition_variable cv;
Controleur ctrl(0);

// TrainAB : Circule de A vers B
void circuleAB(int numTrain){

  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " arrive en A vers B " << endl;
  }

  this_thread::sleep_for(chrono::milliseconds(rand() % 1000));
  
  // Demande d'accès 
  std::unique_lock<std::mutex> lck(mtx);
  cv.wait(lck, [numTrain]{ return ctrl.controlinEnA(numTrain); }); 
  lck.unlock();

  // Traversée 
  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " circule de A vers B  >>>>>> " << endl;
  }
  
  this_thread::sleep_for(chrono::milliseconds(rand() % 100));

  // Sortie
  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " quitte le tronçon de voie unique " << endl;
  }
  
  // Signal au contrôleur
  lck.lock();
  ctrl.controloutEnB(numTrain);
  lck.unlock();
  cv.notify_all();
}

// TrainBA : Circule de B vers A
void circuleBA(int numTrain){

  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " arrive en B vers A " << endl;
  }

  this_thread::sleep_for(chrono::milliseconds(rand() % 1000));
  
  // Demande d'accès
  std::unique_lock<std::mutex> lck(mtx);
  cv.wait(lck, [numTrain]{ return ctrl.controlinEnB(numTrain); }); 
  lck.unlock();

  // Traversée 
  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " circule de B vers A  <<<<<<<<" << endl;
  }

  this_thread::sleep_for(chrono::milliseconds(rand() % 100));
  
  // Sortie 
  {
    std::lock_guard<std::mutex> lk(printMtx);
    cout << "Train n° " << numTrain << " quitte le tronçon de voie unique " << endl;
  }
  
  // Signal au contrôleur
  lck.lock();
  ctrl.controloutEnA(numTrain); 
  lck.unlock();
  cv.notify_all();
}

int main(){
  const int nbr = 9;
  std::srand(std::time(nullptr));
  std::thread trainsAB[nbr];
  std::thread trainsBA[nbr];

  for (int i = 1; i < nbr; i++){
    trainsAB[i] = std::thread(circuleAB, i);
    trainsBA[i] = std::thread(circuleBA, -i); 
  }

  for (int i = 1; i < nbr; i++) {
    if (trainsAB[i].joinable()) trainsAB[i].join(); 
    if (trainsBA[i].joinable()) trainsBA[i].join();   
  }
  return 0;
}
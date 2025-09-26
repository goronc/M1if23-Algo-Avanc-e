#include <iostream>

class LaClasse{
    public :
    //Construction, conversion, affectation et destruction
        LaClasse() : l(0),p(new int(10)){
            std::cout << "LaClasse::LaClasse()\n";
        }

        LaClasse(const LaClasse & lc) : l(lc.l),p(new int(*(lc.p))){ // on créer un nouveau pointeur qui a la meme valeur que lc.p
            std::cout << "LaClasse::LaClasse(const LaClasse & )\n";
        }

        LaClasse(int i) : l(i),p(new int(10)){
            std::cout << "LaClasse::LaClasse(int)\n";
        }

        LaClasse(LaClasse && lc) :  l(lc.l),p(lc.p) { // constructeur par déplacement
            std::cout << "LaClasse::LaClasse(LaClasse &&)\n";
            lc.p = nullptr;
        }

        operator bool() const{
            std::cout << "LaClasse::operator bool() const\n"; 
            return true;
        }

        ~LaClasse(){
            std::cout << "~LaClasse::LaClasse()\n";
            delete p;
        }

        LaClasse & operator=(const LaClasse & c){
            l=c.l; 
            p=new int(*(c.p));
            std::cout << "LaClasse::operator=(const LaClasse &)\n";
            return *this;
        }

        LaClasse & operator=(LaClasse && lc){
             if (this != & lc){
                l=lc.l;
                delete p;
                p=lc.p;
                lc.p=nullptr;
            }
            std::cout << "LaClasse::operator=(LaClasse &&)\n";
            return *this;
            
        }

        //Autre fonction membre
        LaClasse F(LaClasse);
        // Déclaration fonction extérieure amie
        friend std::ostream & operator << (std::ostream & os, const LaClasse & lc);

        private :
            int l;
            int * p = nullptr; // pour faire TP2
};

LaClasse F(LaClasse vv)
{
  std::cout << " in F \n";
  return 8;
}

LaClasse LaClasse::F(LaClasse v)
{
  std::cout << " in LaClasse::F \n";
  return ::F(v);
}

std::ostream & operator << (std::ostream & os, const LaClasse & lc)
{
  os << " in ostream << LaClasse "<< lc.l << std::endl;
  return os;
}

// Testez et analysez la séquence d'appels aux fonctions membres 
// de LaClasse dans le programme suivant :


int main()
{
  LaClasse c1;
  LaClasse c2=LaClasse();

  LaClasse cc1(c1);
  LaClasse cc2=c1;
  LaClasse cc3=LaClasse(c1);// les trois font la meme chose

  LaClasse cv1(5);
  LaClasse cv2=5;
  LaClasse cv3=LaClasse(5);
  LaClasse cv4=(LaClasse)5;// les 4 font la meme chose

  std::cout << std::endl;
  c1=cc1;

  std::cout << std::endl;
  c2=8;

  std::cout << std::endl;
  if(cv1)
    {
      cv1=F(10);
      cv1=F(c1);
      cv1=c1.F(c2);
    }

  std::cout << "Tableaux \n";
  LaClasse tab[3];
  LaClasse *pc=new LaClasse(tab[0]);
  delete pc;
  std::cout << "Avant de sortir ... \n";
  return 0; 
}


// appeller avec l'option -fno-elide-constructors pas d'opti dsur les constructeurr a la compilation
//si cette option n'est pas spécifiée, le compilateur est autorisé à optimiser les appels aux constructeurs
//et à supprimer certains appels redondants (elision de constructeur)  


// RAII : Resource Acquisition Is Initialization ( si une classe a une pointeur elle le gere depuis l'initialisation jusqu'a la destruction)
// Principe de base : une ressource est allouée dans le constructeur et libérée dans le destructeur (si l'objet existe alors le pointeur est valide)
// pour faire TP2 rajouter un pointeur dans LaClasse
 
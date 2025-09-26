#include <iostream>

class Pixel {
    private:
        int r = 0;
        int g = 0;
        int b = 0;
    public:
    //constructeur par default
        Pixel() : r(0),g(0),b(0) {}

        Pixel(int red, int green ,int blue) : r(red),g(green),b(blue) {}

        int get_r(){
            return r;
        };

        int get_g(){
            return g;
        };

        int get_b(){
            return b;
        };

        void set_r(int val){
            r = val;
        };

        void set_g(int val){
            g = val;
        };

        void set_b(int val){
            b = val;
        };
};

class Image{
    private:
        int longeur;
        int hauteur;
        Pixel** tab;

    public:
        Image(int l , int h ) : longeur(l),hauteur(h){
            tab = new Pixel*[hauteur];
            for (int i = 0 ; i < longeur ; i++){
                tab[i] = new Pixel[longeur];
            }
        }

        ~Image(){
            delete tab;
        }

        Pixel get_val(int l,int h){
            return tab[h][l];
        };

        void set_val(int l,int h, Pixel p){
            tab[h][l] = p;
        };

};

int main(int argc, const char * argv[]){
    Pixel p = Pixel();

    std::cout << "Pixel::Pixel() " << p.get_r() << " (constructeur par defaut) " << std::endl;
    std::cout << "Pixel::Pixel() " << p.get_g() << " (constructeur par defaut) " << std::endl;
    std::cout << "Pixel::Pixel() " << p.get_b() << " (constructeur par defaut) " << std::endl;

    p.set_r(1);
    p.set_g(2);
    p.set_b(3);

    std::cout << "Pixel::Pixel() " << p.get_r() << " (après set) " << std::endl;
    std::cout << "Pixel::Pixel() " << p.get_g() << " (après set) " << std::endl;
    std::cout << "Pixel::Pixel() " << p.get_b() << " (après set) " << std::endl;

    Image img = Image(10,20);
    
    for (int i = 0 ; i < 20 ; i++){
        for (int j = 0 ; j < 10 ; j++){
            img.set_val(i,j,Pixel(i,j,i+j));
        }
    }

    for (int i = 0 ; i < 20 ; i++){
        for (int j = 0 ; j < 10 ; j++){
            Pixel p = img.get_val(i,j);
            std::cout << "Pixel(" << i << "," << j << ") = (" << p.get_r() << "," << p.get_g() << "," << p.get_b() << ")" << std::endl;
        }
    }

    return 0;
}
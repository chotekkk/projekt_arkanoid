#include <iostream>

class Paletka{
    private:
        int x,y,vx,szerokosc;
    public:
        Paletka(int sx, int sy, int svx, int sszerokosc){
            x=sx;
            y=sy;
            vx=svx;
            szerokosc=sszerokosc;
        }
        void przesun();
        void odbij();
        void kolizjaSciana();

        int getX(){return x;}
        int getY(){return y;}
        int getVX(){return vx;}
        int getSZ(){return szerokosc;}
};
void Paletka::przesun(){
    x+=vx;
}
void Paletka::odbij(){
    vx=-vx;
}

void Paletka::kolizjaSciana(){
    if(getX()-getSZ()/2<0){
            odbij();
            std::cout<<"HIT LEFT WALL\n";
        }
    if(getX()+getSZ()/2>640){
            odbij();
            std::cout<<"HIT RIGHT WALL\n";
        }
}

int main(){
    Paletka p1(500,100, 10,80);

    for (int i=0; i<100; i++){
        p1.przesun();
        std::cout<<"x= "<< p1.getX()<<" y= " << p1.getY() << std::endl;
        p1.kolizjaSciana();
    }
return 0;
}
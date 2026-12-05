#include <iostream>

class Pilka{
    private:
        int x,y,vx,vy,r;
    public:
        Pilka(int sx, int sy, int svx, int svy, int sr){
            x=sx;
            y=sy;
            vx=svx;
            vy=svy;
            r=sr;
        }
        void przesun();
        void odbijX();
        void odbijY();
        bool kolizjaSciana();

        int getX(){return x;}
        int getY(){return y;}
        int getVX(){return vx;}
        int getVY(){return vy;}
        int getR(){return r;}
};
void Pilka::przesun(){
    x+=vx;
    y+=vy;
}
void Pilka::odbijX(){
    vx=-vx;
}
void Pilka::odbijY(){
    vy=-vy;
}
bool Pilka::kolizjaSciana(){
    bool k=false;
    if(getX()-getR()<0 || getX()+getR()>640){
            odbijX();
            std::cout<<"HIT X\n";
            k=true;
        }
        if(getY()-getR()<0 || getY()+getR()>480){
            odbijY();
            std::cout<<"HIT Y\n";
            k=true;
        }
    return k;
}

int main(){
    Pilka p1(100,100, -10,10, 20);


    for (int i=0; i<100; i++){
        p1.przesun();
        std::cout<<"x= "<< p1.getX()<<" y= " <<p1.getY()<<std::endl;
        p1.kolizjaSciana();
    }
return 0;
}
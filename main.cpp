#include <SFML/Graphics.hpp>
#include <time.h>
#include <sstream>
using namespace sf;

struct point { int x,y; };

void reset(point p[], bool b[], int &x,int &y,float &dy,int &s) {
    x=100; y=100; dy=0; s=0;
    for(int i=0;i<10;i++) {
        p[i]={rand()%330,236-i*55};
        b[i]=rand()%4==0;
    }
}

int main() {
    srand(time(0));
    RenderWindow app(VideoMode(400,533),"Monkey Jungle Jump");
    app.setFramerateLimit(60);

    Texture a,c,m,n;
    a.loadFromFile("images/background.jpg");
    c.loadFromFile("images/platforms.png");
    m.loadFromFile("images/monkey.png");
    n.loadFromFile("images/banana.png");

    Sprite bg(a),p(c),d(m),banana(n);
    bg.setScale(400.f/a.getSize().x,533.f/a.getSize().y);
    p.setScale(.12f,.12f);
    d.setScale(.25f,.25f);
    banana.setScale(.08f,.08f);

    float pw=p.getGlobalBounds().width;
    float mh=d.getGlobalBounds().height;
    float bw=banana.getGlobalBounds().width;
    float bh=banana.getGlobalBounds().height;

    Font f;
    f.loadFromFile("arial.ttf");

    Text title("MONKEY JUNGLE JUMP",f,28),
         start("PRESS ENTER TO PLAY",f,22),
         settings("SETTINGS",f,22),
         info("HOW TO PLAY\n\nLEFT/RIGHT arrow - MOVE\nR - RESTART\nESC - MENU",f,21),
         over("GAME OVER\n\nR - RESTART\nESC - MENU",f,23),
         scoreText("",f,22);

    title.setPosition(25,100);
    start.setPosition(65,220);
    settings.setPosition(145,270);
    info.setPosition(70,160);
    over.setPosition(105,200);
    scoreText.setPosition(10,10);

    point plat[10];
    bool power[10],dead=false;
    int x,y,score,page=0;
    float dy;
    reset(plat,power,x,y,dy,score);

    while(app.isOpen()) {
        Event e;
        while(app.pollEvent(e)) {
            if(e.type==Event::Closed) app.close();

            if(e.type==Event::KeyPressed) {
                if(page==0 && e.key.code==Keyboard::Enter) {
                    reset(plat,power,x,y,dy,score);
                    dead=false; page=1;
                }
                if(page==0 && e.key.code==Keyboard::S) page=2;
                if(e.key.code==Keyboard::Escape) page=0;
                if(page==1 && e.key.code==Keyboard::R) {
                    reset(plat,power,x,y,dy,score);
                    dead=false;
                }
            }
        }

        if(page==1 && !dead) {
            if(Keyboard::isKeyPressed(Keyboard::Left)) x-=5;
            if(Keyboard::isKeyPressed(Keyboard::Right)) x+=5;

            float mw=d.getGlobalBounds().width;
            if(x<-mw) x=400;
            if(x>400) x=-mw;

            float old=y+mh;
            dy+=.2f; y+=dy;
            d.setPosition(x,y);

            for(int i=0;i<10;i++) {
                p.setPosition(plat[i].x,plat[i].y);
                FloatRect m=d.getGlobalBounds(),b=p.getGlobalBounds();

                if(dy>0 && old<=b.top && m.top+m.height>=b.top &&
                   m.left+m.width>b.left+5 && m.left<b.left+b.width-5) {
                    y=b.top-mh;
                    dy=power[i]?-18:-10;
                    power[i]=false;
                    d.setPosition(x,y);
                }
            }

            if(y<236 && dy<0) {
                y=236;
                for(int i=0;i<10;i++) {
                    plat[i].y-=dy;
                    if(plat[i].y>533) {
                        plat[i]={rand()%(400-(int)pw),0};
                        power[i]=rand()%4==0;
                        score++;
                    }
                }
            }
            if(y>533) dead=true;
        }

        app.clear();
        app.draw(bg);

        if(page==0) {
            app.draw(title); app.draw(start); app.draw(settings);
        }
        else if(page==2) app.draw(info);
        else {
            for(int i=0;i<10;i++) {
                p.setPosition(plat[i].x,plat[i].y);
                app.draw(p);

                if(power[i]) {
                    banana.setPosition(plat[i].x+(pw-bw)/2,plat[i].y-bh);
                    app.draw(banana);
                }
            }

            d.setPosition(x,y);
            app.draw(d);

            std::stringstream ss;
            ss<<"Score: "<<score;
            scoreText.setString(ss.str());
            app.draw(scoreText);

            if(dead) app.draw(over);
        }

        app.display();
    }
    return 0;
}

#include "application.h"
#include "player/player.h"

int main(int argc, char *argv[])
{
    Application a(argc, argv);
    a.setStyle("fusion");
    a.applyDefaultStyleSheet();
    Player p(nullptr, &a);
    a.setWindow(&p);
    a.showWindow();

    return a.exec();
}

#include "ICON.h"
#include "Jungle_Icon.h"

struct Icon {
    GLuint texture = 0;
    int width = 0;
    int height = 0;
    bool IsValid = false;
};

struct Logo {
	GLuint texture = 0;
	int width = 0;
	int height = 0;
	bool IsValid = false;
};


std::vector<Icon> HeroIcon;

Icon ICTexture(int Id) {
    switch(Id) {
	case 9995:
		return HeroIcon[18];
        break;
	case 9996:
		return HeroIcon[16];
        break;
	case 9997:
		return HeroIcon[6];
        break;
	case 9998:
		return HeroIcon[16];
        break;
	case 9999:
		return HeroIcon[18];
        break;
    case 1605:
    	return HeroIcon.back();
	default:
	return HeroIcon[Id];
	}
	return HeroIcon[Id];
	
}


std::vector<Icon> SpellIcon;


Icon ICTexture2(int Id) {
    switch(Id) {
	case 9995:
		return SpellIcon[18];
        break;
	case 9996:
		return SpellIcon[16];
        break;
	case 9997:
		return SpellIcon[6];
        break;
	case 9998:
		return SpellIcon[16];
        break;
	case 9999:
		return SpellIcon[18];
        break;
	default:
	return SpellIcon[Id];
	}
	return SpellIcon[Id];
}

int SpellPic(int summonSkillId) {
    int spellPick = 0;
    switch(summonSkillId) {
     case 0:
      spellPick = 0;
            break;
        case 20150:
            spellPick = 1;
            break;
     case 20020:
            spellPick = 2;
            break;
     case 20030:
            spellPick = 3;
            break;
     case 20040:
            spellPick = 4;
            break;
     case 20050:
            spellPick = 5;
            break;
     case 20060:
            spellPick = 6;
            break;
     case 20070:
            spellPick = 7;
            break;
     case 20080:
            spellPick = 8;
            break;
     case 20140:
            spellPick = 9;
            break;
     case 20100:
            spellPick = 10;
            break;
     case 20160:
            spellPick = 11;
            break;
     case 20190:
            spellPick = 12;
            break;
 }
 return spellPick;
}








std::vector<Icon> JungleIcon;

Icon JungleTexture(int Id) {
    switch(Id) {
	case 2002:
		return JungleIcon[18];
        break;
	case 2003:
		return JungleIcon[16];
        break;
	case 2004:
		return JungleIcon[6];
        break;
	case 2005:
		return JungleIcon[16];
        break;
	return JungleIcon[Id];
	}
	return JungleIcon[Id];
}
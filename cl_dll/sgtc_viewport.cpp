#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include <string.h>
#include "r_efx.h"

#include "vgui_TeamFortressViewport.h"
//#include "sgtc_viewport.h"
float v_SubModel;
int lasthud, realteam;
bool b_Nvis;
extern vec3_t v_angles;

float v_Stamina;

int code[255];
int x_cord[255];
int y_cord[255];
int timestay[255];
int sliderA, SlideWaitA;
int sliderB = 160, SlideWaitB;
int x_Id, x_team, Pit[33], Pit2[33];
extern int Change[28];
extern int Total;
extern int WP_Reset;

int superguns;

int v_Pit, v_Pit2;

extern cvar_t  *cust_color;

//corrected new portrait vars
/*
    int zz_Number=0;
	int zz_portrait;
	float zz_hp;
	int zz_team;
	int zz_class;
	int zz_Id;
	int zz_r;
	int zz_g;
	int zz_b;
	char *zz_name;
    int zz_special;
*/
	int Pp_portrait[32];
	float Pp_hp[32];
	int Pp_team[32];
	int Pp_class[32];
	int Pp_Id[32];
	int Pp_r[32];
	int Pp_g[32];
	int Pp_b[32];
	char *Pp_name[32];
    int Pp_special[32];
	static char szBuf[32][128];

void CSGTCViewport::ClearPort( void )
{
	for (int i = 0; i < 33; i++)
	{
         Pp_portrait[i] = 0;
		 Pp_Id[i] = 0;
		 Pit[i] = 0;
		 Pit2[i] = 125;
	}
}

void CSGTCViewport::ClearPortId( int Id )
{
    for (int i = 0; i < 33; i++)
	{
		if (Pp_Id[i] == Id && Pp_portrait[i] != 0)
		{
			Pp_portrait[i] = 0;
			Pp_Id[i] = 0;
			Pit[i] = 0;
		    Pit2[i] = 125;
			return;
		}
	}
}

void CSGTCViewport::ClearOtherTeam( void )
{
    for (int i = 0; i < 33; i++)
	{
		if (Pp_team[i] != x_team && Pp_portrait[i] != 0)
		{
			Pp_portrait[i] = 0;
			Pp_Id[i] = 0;
			Pit[i] = 0;
		    Pit2[i] = 125;
		}
	}
}

void CSGTCViewport::PortInput(	int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special)
{
	if (x_team != team) //dont show own player or enemy
		return;

    for (int i = 0; i < 33; i++)
	{ 
		if (Pp_Id[i] == Id && Pp_portrait[i] != 0) //update and releave
		{
			/*char *msg_text = LookupString( name );
	        msg_text = strcpy( szBuf[i], msg_text );*/
	        Pp_portrait[i] = portrait;
	        Pp_hp[i] = hp;
	        Pp_team[i] = team;
	        Pp_class[i] = classe;
	        Pp_Id[i] = Id;
	        Pp_r[i] = r;
	        Pp_g[i] = g;
	        Pp_b[i] = b;
			Pp_name[i] = LookupString( name );
	        Pp_name[i] = strcpy( szBuf[i], Pp_name[i] );
	        //Pp_name[i] = msg_text;
            Pp_special[i] = special;

			return;
		}
	}

    for (int ij = 0; ij < 33; ij++) //find empty port and fill it
	{ 
         if (Pp_portrait[ij] == 0)
		 {
	        Pp_portrait[ij] = portrait;
	        Pp_hp[ij] = hp;
	        Pp_team[ij] = team;
	        Pp_class[ij] = classe;
	        Pp_Id[ij] = Id;
	        Pp_r[ij] = r;
	        Pp_g[ij] = g;
	        Pp_b[ij] = b;
			Pp_name[ij] = LookupString( name );
	        Pp_name[ij] = strcpy( szBuf[ij], Pp_name[ij] );
	        //Pp_name[ij] = msg_text;
            Pp_special[ij] = special;

			return;
		 }
	}
}


cvar_t	*showportrait;
cvar_t	*radar_hud;

char *sRadioSound[] =
{
	"radio/son00.wav",
	"radio/son01.wav",
	"radio/son02.wav",
	"radio/son03.wav",
	"radio/son04.wav",
	"radio/son05.wav",
	"radio/son06.wav",
	"radio/son07.wav",
	"radio/son08.wav",
	"radio/son09.wav",
	"radio/son10.wav",
	"radio/son11.wav",
	"radio/son12.wav",
	"radio/son13.wav",
	"radio/son14.wav",
	"radio/son15.wav",
	"radio/son16.wav",
	"radio/son17.wav",
	"radio/son18.wav",
	"radio/son19.wav",
	"radio/son20.wav",
	"radio/son21.wav",
	"radio/son22.wav",
	"radio/son23.wav",
	"radio/son24.wav",
	"radio/son25.wav",
	"radio/son26.wav",
	"radio/son27.wav",
	"radio/son28.wav",
	"radio/son29.wav",
};

char *sRadioSoundGoauld[] =
{
	"radio/songoa00.wav",
	"radio/songoa01.wav",
	"radio/songoa02.wav",
	"radio/songoa03.wav",
	"radio/songoa04.wav",
	"radio/songoa05.wav",
	"radio/songoa06.wav",
	"radio/songoa07.wav",
	"radio/songoa08.wav",
	"radio/songoa09.wav",
	"radio/songoa10.wav",
	"radio/songoa11.wav",
	"radio/songoa12.wav",
	"radio/songoa13.wav",
	"radio/songoa14.wav",
	"radio/songoa15.wav",
	"radio/songoa16.wav",
	"radio/songoa17.wav",
	"radio/songoa18.wav",
	"radio/songoa19.wav",
	"radio/songoa20.wav",
	"radio/songoa21.wav",
	"radio/songoa22.wav",
	"radio/songoa23.wav",
	"radio/songoa24.wav",
	"radio/songoa25.wav",
	"radio/songoa26.wav",
	"radio/songoa27.wav",
	"radio/songoa28.wav",
	"radio/songoa29.wav",
};

char *sRadioMessagesReceived[] = 
{
	"#RadioMessage00",
	"#RadioMessage01",
	"#RadioMessage02",
	"#RadioMessage03",
	"#RadioMessage04",
	"#RadioMessage05",
	"#RadioMessage06",
	"#RadioMessage07",
	"#RadioMessage08",
	"#RadioMessage09",
	"#RadioMessage10",
	"#RadioMessage11",
	"#RadioMessage12",
	"#RadioMessage13",
	"#RadioMessage14",
	"#RadioMessage15",
	"#RadioMessage16",
	"#RadioMessage17",
	"#RadioMessage18",
	"#RadioMessage19",
	"#RadioMessage20",
	"#RadioMessage21",
	"#RadioMessage22",
	"#RadioMessage23",
	"#RadioMessage24",
	"#RadioMessage25",
	"#RadioMessage26",
	"#RadioMessage27",
	"#RadioMessage28",
	"#RadioMessage29",
};

char *sRadioGoauldMessagesReceived[] = 
{
	"#RadioMessageGoauld00",
	"#RadioMessageGoauld01",
	"#RadioMessageGoauld02",
	"#RadioMessageGoauld03",
	"#RadioMessageGoauld04",
	"#RadioMessageGoauld05",
	"#RadioMessageGoauld06",
	"#RadioMessageGoauld07",
	"#RadioMessageGoauld08",
	"#RadioMessageGoauld09",
	"#RadioMessageGoauld10",
	"#RadioMessageGoauld11",
	"#RadioMessageGoauld12",
	"#RadioMessageGoauld13",
	"#RadioMessageGoauld14",
	"#RadioMessageGoauld15",
	"#RadioMessageGoauld16",
	"#RadioMessageGoauld17",
	"#RadioMessageGoauld18",
	"#RadioMessageGoauld19",
	"#RadioMessageGoauld20",
	"#RadioMessageGoauld21",
	"#RadioMessageGoauld22",
	"#RadioMessageGoauld23",
	"#RadioMessageGoauld24",
	"#RadioMessageGoauld25",
	"#RadioMessageGoauld26",
	"#RadioMessageGoauld27",
	"#RadioMessageGoauld28",
	"#RadioMessageGoauld29",
};

int getSpriteByPortrait( int p_portrait)
{
	int t_sprite;
	switch ( p_portrait )
	{
	case PORTRAIT_ONEIL:
		t_sprite=gHUD.GetSpriteIndex( "oneill" );
		break;
		
	case PORTRAIT_CARTER:
		t_sprite=gHUD.GetSpriteIndex( "carter" );
		break;
	
	case PORTRAIT_JACKSON:
		t_sprite=gHUD.GetSpriteIndex( "jackson" );
		break;
	
	case PORTRAIT_TEALC:
		t_sprite=gHUD.GetSpriteIndex( "tealc" );
		break;

	case PORTRAIT_SOLDAT:
		t_sprite=gHUD.GetSpriteIndex( "commander" );
		break;
		
	case PORTRAIT_MAITRE:
		t_sprite=gHUD.GetSpriteIndex( "systemlord" );
		break;
	
	case PORTRAIT_ANUBIS:
		t_sprite=gHUD.GetSpriteIndex( "anubis" );
		break;
	
	case PORTRAIT_JAFFA:
		t_sprite=gHUD.GetSpriteIndex( "goauld3" );
		break;

	case PORTRAIT_PRIMA:
		t_sprite=gHUD.GetSpriteIndex( "snakegoauld" );
		break;

	case PORTRAIT_ESCLAVE:
		t_sprite=gHUD.GetSpriteIndex( "horus" );
		break;

	default:
		t_sprite=gHUD.GetSpriteIndex( "inconnu" );
		break;
	}
	return t_sprite;
}

DECLARE_MESSAGE(m_sgtcViewport, AddPortrait)
DECLARE_MESSAGE(m_sgtcViewport, Reset)
DECLARE_MESSAGE(m_sgtcViewport, AboutMe)
DECLARE_MESSAGE(m_sgtcViewport, TogglePor)
DECLARE_MESSAGE(m_sgtcViewport, SetRndTim)
DECLARE_MESSAGE(m_sgtcViewport, NewRnd)
DECLARE_MESSAGE(m_sgtcViewport, ZatTouch )
DECLARE_MESSAGE(m_sgtcViewport, Radio )
DECLARE_MESSAGE(m_sgtcViewport, Armor )
DECLARE_MESSAGE(m_sgtcViewport, Stamina )
DECLARE_MESSAGE(m_sgtcViewport, SubModel )
DECLARE_MESSAGE(m_sgtcViewport, HasKey )
DECLARE_MESSAGE(m_sgtcViewport, HideHud )
DECLARE_MESSAGE(m_sgtcViewport, HudInfoMode )
DECLARE_MESSAGE(m_sgtcViewport, TicketMode )
DECLARE_MESSAGE(m_sgtcViewport, Gtickets )
DECLARE_MESSAGE(m_sgtcViewport, Ttickets )
DECLARE_MESSAGE(m_sgtcViewport, Nvis )
DECLARE_MESSAGE(m_sgtcViewport, Progress )
DECLARE_MESSAGE(m_sgtcViewport, Blip )

char *CSGTCViewport::LookupString( const char *msg, int *msg_dest )
{
	if ( !msg )
		return "";

	if ( msg[0] == '#' ) 
	{
		client_textmessage_t *clmsg = TextMessageGet( msg+1 );
		if ( !clmsg || !(clmsg->pMessage) )
			return (char*)msg;
		if ( msg_dest )
			if ( clmsg->effect < 0 )
				*msg_dest = -clmsg->effect;

		return (char*)clmsg->pMessage;
	}
	else
		return (char*)msg;
}

/*void CSGTCViewport::HitTestPanel::internalMousePressed(MouseCode code)
{
	gEngfuncs.Con_Printf( "internal mouse pressed\n" );
	if (gHUD.m_sgtcViewport.m_cursorVisible)
		gHUD.m_sgtcViewport.mousePressed( code, this);
}*/

void CSGTCViewport::mousePressed(MouseCode code,Panel* panel)
{
	//gEngfuncs.Con_Printf( "mouse pressed\n" );
	if (m_mouseIsOver)
	{
		ShowRadioVGUI();
	}
	
	m_mouseIsOver=0;
	
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::cursorMoved(int x, int y, Panel *panel)
{
	//gEngfuncs.Con_Printf( "cursor moved to %d,%d\n", x, y );
	//m_mouseIsOver=0;

	return; //no radio

	for (int i=1; i<=v_nbPortrait; i++)
	{
		//gEngfuncs.Con_Printf( "i=%d\n", i );
		if (x<ScreenWidth-(64+16)*i)
		{
		//	gEngfuncs.Con_Printf( "x<\n" );
		}
		else if (x>ScreenWidth-(64+16)*(i-1)-16)
		{
		//	gEngfuncs.Con_Printf( "x>\n" );
		}
		else if (y<16)
		{
		//	gEngfuncs.Con_Printf( "y<\n" );
		}
		else if (y>80)
		{
		//	gEngfuncs.Con_Printf( "y>\n" );
		}
		else
		//if (x<ScreenWidth-(64+16)*i || x>ScreenWidth-(64+16)*(i-1)-16 || y<16 || y>80 );
		//	continue;
		{
		//	gEngfuncs.Con_Printf( "i=%d\n", i);
			m_mouseIsOver=i;
		}
	}
	if (!m_mouseIsOver)
		return;
	
	if (m_radioVGUIVisible)
	{
		int t_xPos=ScreenWidth-(64+16)*(m_mouseIsOver-1)-16-3*XRES(80);

		if (t_xPos<0)
			t_xPos=0;

		gViewPort->m_RadioMenu->x_radio=t_xPos;
		gViewPort->m_RadioMenu->y_radio=120;
		gViewPort->m_RadioMenu->clindex=v_portraits[m_mouseIsOver]->v_Id;

		//UpdateRadioVGUIData( 1, "nom" /*v_portraits[m_mouseIsOver]->v_Id, v_nameListe[m_mouseIsOver]*/ );
		//gEngfuncs.Con_Printf( "Updating your data\n" );
	}
	else
	{
		m_radioVGUIVisible=true;
		
		int t_xPos=ScreenWidth-(64+16)*(m_mouseIsOver-1)-16-3*XRES(80);

		if (t_xPos<0)
			t_xPos=0;
		gViewPort->m_RadioMenu->x_radio=t_xPos;
		gViewPort->m_RadioMenu->y_radio=120;

		gViewPort->m_RadioMenu->clindex=v_portraits[m_mouseIsOver]->v_Id;
		ShowRadioVGUI();
	}
}

/*void CSGTCViewport::UpdateRadioVGUIData( int p_portrait, char *p_nom )
{
	//gEngfuncs.Con_Printf( "Updating your data %d, %s\n", p_portrait, p_nom );
	//gEngfuncs.Con_Printf( "Updating your data\n" ); 
}*/

void CSGTCViewport::ShowMouse( void )
{
	m_cursorVisible=true;
	//m_HitTestPanel.setVisible( false );
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::HideMouse( void )
{
	m_cursorVisible=false;
	m_mouseIsOver=0;
	m_radioVGUIVisible=false;
	gViewPort->HideTopMenu();
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::ShowRadioVGUI( void )
{
	
	
/*	if (gViewPort->m_RadioMenu)
	{*/
	gViewPort->m_RadioMenu->Reset();
//	}
	gViewPort->m_RadioMenu->SetMenuID( 22 );
	gViewPort->m_RadioMenu->SetActive( true );
	gViewPort->m_RadioMenu->setVisible( true );
	gViewPort->m_RadioMenu->setParent(gViewPort);
	gViewPort->m_pCurrentMenu = gViewPort->m_RadioMenu;
	gViewPort->m_pCurrentMenu->Open();
	gViewPort->UpdateCursorState();

//	gEngfuncs.Con_Printf( "Show Radio VGUI\n" );
}

int CSGTCViewport::Init(void)
{
	v_nbPortrait = 0;
	v_paralized = 0;
	v_monArmure = 0;
	v_portIsVisible=true;

	HOOK_MESSAGE(AddPortrait);
	HOOK_MESSAGE(Reset);
	HOOK_MESSAGE(AboutMe);
	HOOK_MESSAGE(TogglePor);
	HOOK_MESSAGE(SetRndTim);
	HOOK_MESSAGE(NewRnd);
	HOOK_MESSAGE(ZatTouch);
	HOOK_MESSAGE(Radio);
	HOOK_MESSAGE(Armor);
	HOOK_MESSAGE(Stamina);
    HOOK_MESSAGE(SubModel);
    HOOK_MESSAGE(HasKey);
    HOOK_MESSAGE(HideHud);
    HOOK_MESSAGE(HudInfoMode);
    HOOK_MESSAGE(TicketMode);
    HOOK_MESSAGE(Gtickets);
    HOOK_MESSAGE(Ttickets);
    HOOK_MESSAGE(Progress);
    HOOK_MESSAGE(Blip);

	m_iFlags |= HUD_ACTIVE;
	gHUD.AddHudElem(this);

	radar_hud = gEngfuncs.pfnRegisterVariable ( "view_radar", "1", 0 );
	showportrait = gEngfuncs.pfnRegisterVariable ( "view_portraits", "1", 0 );
/*	gViewPort->m_RadioMenu=new CSGTCRadioMenu( 100, false, 0, 0, XRES(80)*3, YRES(20)*10 );
	gViewPort->m_RadioMenu->setParent( gViewPort );
	gViewPort->m_RadioMenu->setVisible( false );*/
/*	m_HitTestPanel.setBgColor(0,0,0,255);
	m_HitTestPanel.setParent(this);
	m_HitTestPanel.setBounds(0, 0, ScreenWidth, ScreenHeight);
	m_HitTestPanel.addInputSignal(this);
	setVisible(true);
	m_HitTestPanel.setVisible(true);*/
	//CSGTCRadioMenu

	ClearPort();
	return 1;
}

int CSGTCViewport::VidInit( void )
{
	int t_sprite;
	/*t_sprite=gHUD.GetSpriteIndex( "viepleine" );
	m_rcHealthFull = &gHUD.GetSpriteRect( t_sprite );
	m_HealthFull = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "vievide" );
	m_rcHealthEmpty = &gHUD.GetSpriteRect( t_sprite );
	m_HealthEmpty = gHUD.GetSprite( t_sprite );*/

	t_sprite=gHUD.GetSpriteIndex( "zat_touch" );
	m_rcZatTouched = &gHUD.GetSpriteRect( t_sprite );
	m_ZatTouched = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_left" );
	m_rcHudLeft = &gHUD.GetSpriteRect( t_sprite );
	m_HudLeft = gHUD.GetSprite( t_sprite );

	/*t_sprite=gHUD.GetSpriteIndex( "naquada" );
	m_rcNaquada = &gHUD.GetSpriteRect( t_sprite );
	m_Naquada = gHUD.GetSprite( t_sprite );*/

	t_sprite=gHUD.GetSpriteIndex( "port_left" );
	m_rcPortraitLeft = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitLeft = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "ticketdock" );
	m_rcTdock = &gHUD.GetSpriteRect( t_sprite );
	m_Tdock = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "port_right" );
	m_rcPortraitRight = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitRight = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "port_mid" );
	m_rcPortraitMiddle = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitMiddle = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_right" );
	m_rcHudRight = &gHUD.GetSpriteRect( t_sprite );
	m_HudRight = gHUD.GetSprite( t_sprite );
	
	/*t_sprite=gHUD.GetSpriteIndex( "empty" );
	m_rcHudEmpty = &gHUD.GetSpriteRect( t_sprite );
	m_HudEmpty = gHUD.GetSprite( t_sprite );*/
	
	t_sprite=gHUD.GetSpriteIndex( "drugs" );
	m_rcDrugs = &gHUD.GetSpriteRect( t_sprite );
	m_Drugs = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "armor_bar" );
	m_rcHudArmorBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudArmorBar = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "life_bar" );
	m_rcHudLifeBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudLifeBar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "stamn_bar" );
	m_rcHudStamnBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudStamnBar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "bombkey" );
	m_rcHudKey = &gHUD.GetSpriteRect( t_sprite );
	m_HudKey = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "ammoline" );
	m_rcHudLine = &gHUD.GetSpriteRect( t_sprite );
	m_HudLine = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_top" );
	m_rcHudTop = &gHUD.GetSpriteRect( t_sprite );
	m_HudTop = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "radar" );
	m_rcSgtcRadar = &gHUD.GetSpriteRect( t_sprite );
	m_SgtcRadar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "pbar" );
	m_rcPbar = &gHUD.GetSpriteRect( t_sprite );
	m_Pbar = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "pbare" );
	m_rcPbare = &gHUD.GetSpriteRect( t_sprite );
	m_Pbare = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "needle" );
	m_rcNeedle = &gHUD.GetSpriteRect( t_sprite );
	m_Needle = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "blip" );
	m_rcBlip = &gHUD.GetSpriteRect( t_sprite );
	m_Blip = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "tacdisp" );
	m_rcTdisp = &gHUD.GetSpriteRect( t_sprite );
	m_Tdisp = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "slidein" );
	m_rcSlider = &gHUD.GetSpriteRect( t_sprite );
	m_Slider = gHUD.GetSprite( t_sprite );
	return 1;
}

int CSGTCViewport::Draw( float flTime )
{
	int port_count=0;
	int t_xPos=0;
	int t_yPos=0;
	int repos_radar=0;
	bool IsObserver = true;

	if (gHUD.m_iHideHUDDisplay < 2)
	{
	    // Start Right Hud
		t_xPos=ScreenWidth-(m_rcHudRight->right-m_rcHudRight->left);
		t_yPos=ScreenHeight-(m_rcHudRight->bottom-m_rcHudRight->top);

		SPR_Set(m_HudRight, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcHudRight);
	    // End Right Hud
		t_xPos=0;
	    t_yPos=0;

	if (showportrait->value) //endos portrait remake
    {
	ClearOtherTeam(); //remove all no friendly portraits
	for ( int pp = 0; pp < 33; pp++ )
	{
        if (Pp_portrait[pp] > 0 && Pp_team[pp] == x_team)
		{
			if (Pp_Id[pp] != x_Id)
			{
            port_count++;
			t_xPos=ScreenWidth-(port_count*(64+16) + 16);
		    SPR_Set(m_PortraitMiddle, 125, 125, 125);
		    SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitMiddle); 
			DrawPortCell(Pp_portrait[pp], Pp_hp[pp], Pp_team[pp], Pp_class[pp], Pp_Id[pp], Pp_r[pp], Pp_r[pp], Pp_b[pp], Pp_name[pp], 0, t_xPos + 9, t_yPos + 18, pp, false);
			}
/*			else
			{
			zz_Number = pp;
			zz_portrait = Pp_portrait[pp]; zz_hp = Pp_hp[pp]; zz_team = Pp_team[pp]; zz_class = Pp_class[pp]; zz_Id = Pp_Id[pp]; zz_r = Pp_r[pp]; zz_g = Pp_g[pp];
	        zz_b = Pp_b[pp]; zz_name = Pp_name[pp]; zz_special = Pp_special[pp];
			}*/
		}
	}

	if (t_xPos)
	{
		t_xPos-=16;
		t_yPos=0;
		SPR_Set(m_PortraitLeft, 125, 125, 125 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitLeft);
		t_xPos=ScreenWidth-16;
		SPR_Set(m_PortraitRight, 125, 125, 125 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitRight);
	}
	} // end portrait remade

    if (!showportrait->value || !port_count)
		repos_radar = 112 - 8;
	
	//radar
    if (radar_hud->value)
	{
	if ((int)v_SubModel == 1)
	    SPR_Set(m_SgtcRadar, 0, 120, 0);
	else
	    SPR_Set(m_SgtcRadar, 120, 0, 0);

	m_rcSgtcRadar->top = 200;
	m_rcSgtcRadar->bottom = 200;
	
	SPR_DrawAdditive( 0, ScreenWidth - 8 - 200, 112 - repos_radar, m_rcSgtcRadar);
	int red,green,blue, xset, yset;

	for ( int s = 1; s <= 255; s++ )
		if (code[s] > 0)
		{
			red = green = blue = 0;
			if ((int)v_SubModel == 1)
		        red = timestay[s] * 0.7;
	        else
		        green = red = timestay[s] * 0.7;

            xset = (x_cord[s] - (x_cord[s] * 2));
			yset = /*(*/y_cord[s]/* - (y_cord[s] * 2))*/;

            SPR_Set(m_Blip, red, green, blue);
			SPR_DrawAdditive( code[s] - 1, ScreenWidth - 110 + xset - 8, 210 + yset - 8 - repos_radar, m_rcBlip);

			timestay[s] -= 5;
			if (timestay[s] < 1)
				code[s] = 0;
		}

	red = green = blue = 0;
	if ((int)v_SubModel == 1)
		red = 210;
	else
		green = red = 210;

    SPR_Set(m_Needle, red, green, blue);
	int Pos, Axis = v_angles.y;
    if (Axis < 11 || Axis > 349)
		Pos = 0;
	else if (Axis > 10 && Axis < 33)
		Pos = 1;
	else if (Axis > 32 && Axis < 56)
		Pos = 2;
	else if (Axis > 54 && Axis < 78)
		Pos = 3;
	else if (Axis > 77 && Axis < 101)
		Pos = 4;
	else if (Axis > 100 && Axis < 123)
		Pos = 5;
	else if (Axis > 122 && Axis < 146)
		Pos = 6;
	else if (Axis > 145 && Axis < 168)
		Pos = 7;
	else if (Axis > 167 && Axis < 191)
		Pos = 8;
	else if (Axis > 190 && Axis < 202)
		Pos = 9;
	else if (Axis > 201 && Axis < 236)
		Pos = 10;
	else if (Axis > 235 && Axis < 258)
		Pos = 11;
	else if (Axis > 257 && Axis < 281)
		Pos = 12;
	else if (Axis > 281 && Axis < 303)
		Pos = 13;
	else if (Axis > 302 && Axis < 326)
		Pos = 14;
	else if (Axis > 325 && Axis < 350)
		Pos = 15;

	Pos += 3;
	if (Pos > 15)
		Pos = Pos - 16;

    Pos = 15 - Pos;
	if (Pos < 0)
        Pos = 0;
	SPR_DrawAdditive( Pos, ScreenWidth - 110 - 14, 210 - 14 - repos_radar, m_rcNeedle);
	}
    //endradar

		    //slide out 1
	    if (!v_HudInfoMode && sliderA < 29 && SlideWaitA < 50)
            SlideWaitA++;

        if (!v_HudInfoMode && sliderA < 29 && SlideWaitA == 50)
			sliderA += 1;
		else if (v_HudInfoMode > 0 && sliderA > 0)
			sliderA -= 1;

		t_xPos=96;
		t_yPos=ScreenHeight-(m_rcTdisp->bottom - m_rcTdisp->top) - 55 + sliderA;

		SPR_Set(m_Tdisp, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcTdisp);
        //end slideout 1
		
/*		// Start Right Hud
		t_xPos=ScreenWidth-(m_rcHudRight->right-m_rcHudRight->left);
		t_yPos=ScreenHeight-(m_rcHudRight->bottom-m_rcHudRight->top);

		SPR_Set(m_HudRight, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcHudRight);
	    // End Right Hud*/

        // Start Left Hud
		t_xPos=0;
		t_yPos=ScreenHeight-(m_rcHudLeft->bottom-m_rcHudLeft->top);

		SPR_Set(m_HudLeft, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcHudLeft);
		// End Left Hud
	
	

		if (v_monPortrait && v_monHudPortrait) //start view portrait
		{
		t_xPos=ScreenWidth-78;
		t_yPos=ScreenHeight-142;

	    int a=125, rr=0, gg=0, bb=0;
	
	    int xsetting[10];
	    for (int u=0; u <= 10; u++)
		    xsetting[u]=0;

	    rr=gg=bb=a;
	    int temp = v_special;

	    //decode
	    if (temp >= 192)
		{
        xsetting[5] = 2;
		temp -= 192;
		}
	    if (temp >= 96)
		{
        xsetting[5] = 1;
		temp -= 96;
		}
        if (temp >= 48)
		{
        xsetting[4] = 1;
		temp -= 48;
		}
        if (temp >= 24)
		{
        xsetting[3] = 2;
		temp -= 24;
		}
        if (temp >= 12)
		{
        xsetting[3] = 1;
		temp -= 12;
		}
        if (temp >= 6)
		{
        xsetting[2] = 1;
		temp -= 6;
		}
        if (temp >= 3)
		{
        xsetting[1] = 1;
		temp -= 3;
		}
        if (temp >= 2)
		{
        xsetting[0] = 1;
		temp -= 2;
		}
	    //end decode

	    if (v_maVie > 0)
		{
	    if (xsetting[3] == 2)
		{ 
		if (v_Pit > 5)
		{rr = 243; gg = 183; bb = 0;}
		else
		{rr = 255; gg = 213; bb = 83;}
		
		v_Pit++;

		if (v_Pit > 10)
			v_Pit = 0;
		}

	    if (xsetting[3] == 1)
		{
		rr = gg = bb = v_Pit2;
		if (v_Pit2 > 50)
			v_Pit2-=2;
		}
	    else
		{
		if (v_Pit2 < 125)
		{
			rr = gg = bb = v_Pit2;
			v_Pit2+=2;
		}
		}

	    if (xsetting[2])
		{ rr = 120; gg = 120; bb = 50;}
		}

	    if (v_maVie < 1)
		{gg=0; bb=0;}

		v_monPortSpr = gHUD.GetSprite( v_monHudPortrait );
	
		SPR_Set(v_monPortSpr, rr, gg, bb );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, v_monprcspr);

		if (v_maVie)
		{
        if (xsetting[0])
		{
		SPR_Set(m_ZatTouched, 0, 130, 256 );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, m_rcZatTouched);
		}
	    else if (xsetting[1])
		{
        SPR_Set(m_Drugs, 190, 0, 190 );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, m_rcDrugs);
		}
		}
		}
		//end player portrait

		wrect_t t_rcf;
		float t_height;
		
		
		t_xPos=4;
		t_yPos=ScreenHeight-(152-128);
		int healthx=v_maVie;
		if ( healthx < 0 )
			healthx = 0;
		float w=(100.0-healthx)/100.0;
		t_height=m_rcHudLifeBar->top-m_rcHudLifeBar->bottom;
		t_rcf.left=m_rcHudLifeBar->left;
		t_rcf.right=m_rcHudLifeBar->right;
		t_rcf.top=m_rcHudLifeBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudLifeBar->bottom;

		if ((v_maVie > 0) && (v_maVie < 101))
		{
			SPR_Set(m_HudLifeBar, 180 * w, 180-(180 * w), 0 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}

		//bomb progress
		if (v_progressbar > 0 && v_progressbar < 101)
		{
		t_xPos = ((ScreenWidth/2) - 64)-7;
		t_yPos = (ScreenHeight - (ScreenHeight / 4))-7;

		t_rcf.left=m_rcPbare->left;
		t_rcf.right=m_rcPbare->right;
		t_rcf.top=m_rcPbare->top;
		t_rcf.bottom=m_rcPbare->bottom;

		SPR_Set(m_Pbare, 120, 120, 120 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, &t_rcf);

		//overbar

		t_xPos = (ScreenWidth/2) - 64;
		t_yPos = ScreenHeight - (ScreenHeight / 4);

		healthx = v_progressbar;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_rcf.left=m_rcPbar->left;
		t_rcf.right=m_rcPbar->right-int( (int(m_rcPbar->right)*w) );
		t_rcf.top=m_rcPbar->top;
		t_rcf.bottom=m_rcPbar->bottom;

		SPR_Set(m_Pbar, 180 * w, 180-(180 * w), 0 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, &t_rcf);
		}

		// armor
		t_xPos=28;
		t_yPos=ScreenHeight-(152-128);
		healthx=v_monArmure;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_height=m_rcHudArmorBar->top-m_rcHudArmorBar->bottom;
		t_rcf.left=m_rcHudArmorBar->left;
		t_rcf.right=m_rcHudArmorBar->right;
		t_rcf.top=m_rcHudArmorBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudArmorBar->bottom;

		if ((v_monArmure > 0) && (v_monArmure < 101))
		{
			int gg;
			if ((w * 180) > 90)
				gg = 90-((w * 180)/2);
			else
			    gg = ((w * 180)/2);

			SPR_Set(m_HudArmorBar, 180 * w, gg, 200-(200 * w) );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}
		// Fin de l'affichage de l'armure
		
		//stamina bar
		t_xPos=52;
		t_yPos=ScreenHeight-(152-128);
		healthx=v_Stamina;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_height=m_rcHudStamnBar->top-m_rcHudStamnBar->bottom;
		t_rcf.left=m_rcHudStamnBar->left;
		t_rcf.right=m_rcHudStamnBar->right;
		t_rcf.top=m_rcHudStamnBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudStamnBar->bottom;

		if ((v_Stamina > 0) && (v_Stamina < 101))
		{
			SPR_Set(m_HudStamnBar, 240, 180-(180 * w), 0 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}

		// Affichage des munitions
		t_xPos=70;
		t_yPos=ScreenHeight-32-5;
		if (v_ammoclip>0)
			gHUD.DrawHudNumber(t_xPos, t_yPos, DHN_3DIGITS | DHN_DRAWZERO, v_ammoclip, 125, 125, 125);
		
		t_xPos=130;
		if (v_ammocount>0)
			gHUD.DrawHudNumber(t_xPos, t_yPos, DHN_3DIGITS | DHN_DRAWZERO, v_ammocount, 125, 125, 125);
		
		if ( (v_ammoclip > 0) && (v_ammocount > 0) )
		{
			// draw the | bar
			SPR_Set(m_HudLine, 125, 125, 125 );
			SPR_DrawAdditive( 0, 120, ScreenHeight-32-5, m_rcZatTouched);
		}
		

		if (v_SgtcAmmo)
		{
			t_xPos=75;
			t_yPos=ScreenHeight-52;
			wrect_t t_ammo;
			t_ammo.bottom=v_rcSgtcAmmo->bottom+8;
			t_ammo.top=v_rcSgtcAmmo->top;
			t_ammo.left=v_rcSgtcAmmo->left;
			t_ammo.right=v_rcSgtcAmmo->left+107;

			SPR_Set(v_SgtcAmmo, 120, 120, 120 );
			SPR_DrawHoles( 0, t_xPos, t_yPos, &t_ammo);	
		}
		// Fin de l'affichage des munitions

		// Affichage de l'arme
		if (v_SgtcWeapon)
		{
			t_xPos=ScreenWidth-184;//+(176-(v_rcSgtcWeapon->right-v_rcSgtcWeapon->left) )/2;
			t_yPos=ScreenHeight-56;//+(48-(v_rcSgtcWeapon->bottom-v_rcSgtcWeapon->top) )/2;

			v_rcSgtcWeapon->top=0;
			v_rcSgtcWeapon->bottom=48;
			v_rcSgtcWeapon->left=0;
			v_rcSgtcWeapon->right=176;
			SPR_Set(v_SgtcWeapon, 120, 120, 120 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos, v_rcSgtcWeapon);
		}
		// Fin de l'affichage de l'arme

		// Affichage du radar
		//SPR_Set(m_HudTop, 120, 120, 120);
		//SPR_DrawHoles( 0, 0/*x*/, 0/*y*/, m_rcHudTop);
		
		//SPR_Set(m_SgtcRadar, 120, 120, 120);
		//SPR_DrawHoles( 0, 24/*x*/, 16/*y*/, m_rcSgtcRadar);
		// Fin de l'affichage du radar
		
		//slide out 2
	    if ((int)v_HasKey < 1 && sliderB < 160 && SlideWaitB < 70)
            SlideWaitB++;

        if ((int)v_HasKey > 0 && sliderB > 0)
			sliderB -= 2;
		else if ((int)v_HasKey < 1 && sliderB < 160 && SlideWaitB == 70)
			sliderB += 2;

		t_xPos = -20 - sliderB;
		t_yPos = ScreenHeight-350;

		SPR_Set(m_Slider, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcSlider);

		int xPos;
        int yPos;

        if ((int)v_HasKey > 0 && !sliderB)  //has key logo
		{
		SlideWaitB = 0;
		wrect_t t_rcfx;
		xPos=47;
		yPos=ScreenHeight-320;

		t_rcfx.left=m_rcHudKey->left;
		t_rcfx.right=m_rcHudKey->right;
		t_rcfx.top=m_rcHudKey->top;
		t_rcfx.bottom=m_rcHudKey->bottom;

		SPR_Set(m_HudKey, 0, 100, 0 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		if (b_ticketmode)  //ticket monitor
		{
		wrect_t t_rcfx;
		xPos=0;
		yPos=ScreenHeight-(m_rcTdock->bottom-m_rcTdock->top) - 104;

		t_rcfx.left=m_rcTdock->left;
		t_rcfx.right=m_rcTdock->right;
		t_rcfx.top=m_rcTdock->top;
		t_rcfx.bottom=m_rcTdock->bottom;

		SPR_Set(m_Tdock, 125, 125, 125 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		if (v_HudInfoMode>0 && !sliderA)  //tac type select logo
		{
        int t_sprite;

        SlideWaitA = 0;

		if (v_HudInfoMode == 1)
			 t_sprite=gHUD.GetSpriteIndex( "tac_red");
		if (v_HudInfoMode == 2)
			 t_sprite=gHUD.GetSpriteIndex( "tac_yellow");
		if (v_HudInfoMode == 3)
			 t_sprite=gHUD.GetSpriteIndex( "tac_green");

	    m_rcHudInfoMode = &gHUD.GetSpriteRect( t_sprite );
	    m_HudInfoMode = gHUD.GetSprite( t_sprite );

		wrect_t t_rcfx;
		xPos=115;
		yPos=ScreenHeight-76;

		t_rcfx.left=m_rcHudInfoMode->left;
		t_rcfx.right=m_rcHudInfoMode->right;
		t_rcfx.top=m_rcHudInfoMode->top;
		t_rcfx.bottom=m_rcHudInfoMode->bottom;

		SPR_Set(m_HudInfoMode, 125, 125, 125 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		IsObserver = false;
	}

	//Fin de l'affichage du temps

	// Affichage du temps
	if ( v_timeState && !b_ticketmode)
	{
		float t_timeLeft=v_roundTime+v_roundStart-gEngfuncs.GetClientTime();
	
		int t_nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).right - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).left;
		int t_nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).top - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).bottom;

		int t_xPos=ScreenWidth/2;
		int t_yPos=0;

		if ( !IsObserver )
		{
			t_xPos = 35;
			t_yPos = ScreenHeight - 142;
		}
		else
		{
            t_yPos = ScreenHeight / 10;
		}
	
		gHUD.DrawHudNumber(t_xPos-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO | DHN_2DIGITS, t_timeLeft / 60, 168, 211, 255 );
		
		SPR_Set(gHUD.GetSprite(gHUD.GetSpriteIndex("2points") ), 168, 211, 255 );
		SPR_DrawAdditive( 0, t_xPos-(t_nbWidth)/8, t_yPos, &gHUD.GetSpriteRect(gHUD.GetSpriteIndex("2points")));
	
		gHUD.DrawHudNumber(t_xPos+(t_nbWidth*3)/8, t_yPos, DHN_DRAWZERO | DHN_2DIGITS | DHN_ALLNBS, (int)t_timeLeft % 60, 168, 211, 255 );
	}

	//ticket meter
	if ( b_ticketmode)
	{
		int t_nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).right - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).left;
		int t_nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).top - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).bottom;

		int t_xPos=ScreenWidth/2;
		int t_yPos=0;

		if ( !IsObserver )
		{
			t_xPos = 56;
			t_yPos = ScreenHeight - 142;
		}
		else
		{
            t_yPos = ScreenHeight / 9;
		}

		int hundermod = 13;

		if (T_tickets > 99)
            t_xPos -= hundermod; 

		gHUD.DrawHudNumber(t_xPos-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO | DHN_2DIGITS, T_tickets, 168, 211, 255 );

		if (T_tickets > 99 )
            t_xPos += hundermod;

		if (G_tickets > 99)
            t_xPos -= hundermod; 

		t_xPos+=47;
		gHUD.DrawHudNumber(t_xPos-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO | DHN_2DIGITS, G_tickets, 168, 211, 255 );

		if (G_tickets > 99 )
            t_xPos += hundermod;
	}	
	
	return 1;
}

/*void CSGTCViewport::NVG( void )
{
	cl_entity_t *ent;

	for ( int i = 1; i < MAX_PLAYERS; i++ )
	{
	ent = gEngfuncs.GetEntityByIndex( i );
	ent->curstate.rendermode = kRenderTransAdd;
    ent->curstate.rendercolor.r = 255 ; //r 
    ent->curstate.rendercolor.g = 0 ; //g 
    ent->curstate.rendercolor.b = 0 ; //b
	}
}*/

void CSGTCViewport::UpdateMyPortrait( int p_portrait, float p_vie, int p_r, int p_g, int p_b, int p_special )
{
	v_monPortrait=p_portrait;
	v_maVie=p_vie;
	v_r=p_r;
	v_g=p_g;
	v_b=p_b;
	v_special=p_r;
    //gEngfuncs.Con_Printf("%d\n", p_r);

	v_monHudPortrait=getSpriteByPortrait( v_monPortrait );

	v_monprcspr = &gHUD.GetSpriteRect( v_monHudPortrait );
}

void CSGTCViewport::AddPortrait( char *p_nom, int p_portrait, float p_vie, int p_team, int p_classe, int p_Id, int p_r, int p_g, int p_b, int p_special )
{
	if ( (p_portrait<=0) || (p_portrait>10) )
		return;

	if (v_nbPortrait >= MAX_PORTRAIT-1)
		return;
/*
	if (p_nom == "" || p_team == 0)
		return;
*/
/*	int PortCount;

	for (int cc=1; cc<=MAX_PORTRAIT; cc++)
		if (v_portraits[cc])
		    PortCount++;

    v_nbPortrait = PortCount;*/

	for (int i=1; i<=v_nbPortrait; i++)
	{
		if (v_portraits[i]->v_Id==p_Id)
		{
			
		/*    char *t_msg_text = LookupString( p_nom );
			t_msg_text = strcpy( v_nameListe[i], t_msg_text );
//			strcpy( v_portraits[i]->v_nom, t_msg_text );
			//v_portraits[i]->v_nom=t_msg_text;*/
			v_portraits[i]->v_vie=p_vie;
			v_portraits[i]->v_classe=p_classe;
			v_portraits[i]->v_team=p_team;
			v_portraits[i]->v_r=p_r;
			v_portraits[i]->v_g=p_g;
			v_portraits[i]->v_b=p_b;
			//v_portraits[i]->v_special=p_special;
//			v_portraits[i]->v_Id=p_Id;
			return;
		}
	}

	int t_xPos, t_yPos;
	
	t_xPos = ScreenWidth - (64 + 16) * ( v_nbPortrait );
	t_yPos = 20;

	for (int im=1; im<=v_nbPortrait; im++)
	{
		if (!v_portraits[im] || !v_portraits[im]->v_isVisible)
		{
			t_xPos = ScreenWidth - (64 + 16) * ( im );
		    v_portraits[im] = new CPortrait( p_portrait, t_xPos, t_yPos );
		    v_portraits[im]->Init( );
		    v_portraits[im]->VidInit( );
		    v_portraits[im]->SetVisible( v_portIsVisible );
			return;
		}
	}

	v_nbPortrait++;
	
	t_xPos = ScreenWidth - (64 + 16) * ( v_nbPortrait );
	t_yPos = 20;
//	gEngfuncs.Con_Printf( "Addportrait niv4\n" );
	
	if (!v_portraits[v_nbPortrait])
	{
		v_portraits[v_nbPortrait] = new CPortrait( p_portrait, t_xPos, t_yPos );
		v_portraits[v_nbPortrait]->Init( );
		v_portraits[v_nbPortrait]->VidInit( );
		v_portraits[v_nbPortrait]->SetVisible( v_portIsVisible );
	}
	else
	{
		v_portraits[v_nbPortrait]->ChangePortrait( p_portrait );
		v_portraits[v_nbPortrait]->SetVisible( v_portIsVisible );
	}

//	char t_char[128];	
/*	char *t_msg_text = LookupString( p_nom );
	t_msg_text = strcpy( v_nameListe[i], t_msg_text );
	*/
//	strcpy( v_portraits[v_nbPortrait]->v_nom, t_msg_text );
//	v_portraits[v_nbPortrait]->v_nom=t_msg_text;
	v_portraits[v_nbPortrait]->v_vie=p_vie;
	v_portraits[v_nbPortrait]->v_classe=p_classe;
	v_portraits[v_nbPortrait]->v_team=p_team;
	v_portraits[v_nbPortrait]->v_Id=p_Id;
	v_portraits[v_nbPortrait]->v_r=p_r;
	v_portraits[v_nbPortrait]->v_g=p_g;
    v_portraits[v_nbPortrait]->v_b=p_b;
	//v_portraits[v_nbPortrait]->v_special=p_special;
//	gEngfuncs.Con_Printf( "Portrait ajoute\n" );

		//set nightvision colour
	/*ClientCmd("nv_color 0");

	if (p_team == 1)
		ClientCmd("nv_color 1");*/
}

void CSGTCViewport::SetTimeState( int p_valeur )
{
	v_timeState=p_valeur;
}

void CSGTCViewport::UpdateMyAmmo( int p_count, int p_clip/*, HSPRITE p_SgtcAmmo */)
{
	v_ammocount=p_count;
	v_ammoclip=p_clip;
	/*if (v_SgtcAmmo!=p_SgtcAmmo)
		v_rcSgtcAmmo=&gHUD.GetSpriteRect( p_SgtcAmmo );
	
	v_SgtcAmmo=p_SgtcAmmo;*/
}

void CSGTCViewport::UpdateWeaponSprite( HSPRITE p_SgtcWeapon )
{
	if (v_SgtcWeapon!=p_SgtcWeapon)
		v_rcSgtcWeapon=&gHUD.GetSpriteRect( p_SgtcWeapon );

	v_SgtcWeapon=p_SgtcWeapon;
}

extern char* ConvertCRtoNL( char *str );
//extern void HUD_PlaySound( char *sound, float volume );
extern void EV_PlayRadioSound( int clientindex, vec3_t origin, char *pSound );

int CSGTCViewport:: MsgFunc_Radio(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int message=READ_BYTE();
	int clindex=READ_BYTE();
	char sz[128];
	
	GetPlayerInfo( clindex, &g_PlayerInfoList[clindex] );
	const char *pName = g_PlayerInfoList[clindex].name;

	char *temp=CHudTextMessage::BufferedLocaliseTextString( sRadioMessagesReceived[message]);
	
	if ( g_PlayerExtraInfo[clindex].teamnumber == 2)
	{	
		temp=CHudTextMessage::BufferedLocaliseTextString( sRadioGoauldMessagesReceived[message]);
		sprintf( sz, "%c(Radio)%s: %s", 2, pName, temp ); 		
		EV_PlayRadioSound( clindex, Vector(0,0,0), sRadioSoundGoauld[message]);
	}
	else if (g_PlayerExtraInfo[clindex].teamnumber == 1)
	{
		sprintf( sz, "%c(Radio)%s: %s", 2, pName, temp );
		EV_PlayRadioSound( clindex, Vector(0,0,0), sRadioSound[message]);
	}
	gHUD.m_SayText.SayTextPrint( ConvertCRtoNL( sz ), 128/*128*/, clindex );

	return 1;
}

int CSGTCViewport:: MsgFunc_AddPortrait(const char *pszName,  int iSize, void *pbuf )
{

	BEGIN_READ( pbuf, iSize );
	int t_portrait = READ_SHORT();
	float t_vie = READ_LONG();
	int t_team = READ_SHORT();
	int t_classe = READ_SHORT();
	int t_Id = READ_SHORT();
	int t_r = READ_SHORT();
	int t_g = READ_SHORT();
	int t_b = READ_SHORT();
	char *t_nom = READ_STRING();
	int t_special = READ_BYTE();

    PortInput(t_portrait, t_vie, t_team, t_classe, t_Id, t_r, t_g, t_b, t_nom, t_special);

    if (v_Id==t_Id)
		UpdateMyPortrait( t_portrait, t_vie, t_r, t_g, t_b, t_special );

	x_Id = v_Id;
	if (v_Id == t_Id)
	    x_team = t_team;
	return 1;
}

int CSGTCViewport:: MsgFunc_AboutMe(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_maTeam = READ_SHORT();
//	v_monNom = READ_STRING();
	v_Id = READ_SHORT();

	return 1;
}

int CSGTCViewport:: MsgFunc_Armor(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_monArmure=READ_SHORT();
	superguns=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_Stamina(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_Stamina=READ_SHORT();
	return 1;
}

int CSGTCViewport:: MsgFunc_HudInfoMode(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_HudInfoMode=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_TicketMode(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int temper=READ_BYTE();
	if (temper > 0)
		b_ticketmode = true;
	else
		b_ticketmode = false;

	return 1;
}

int CSGTCViewport:: MsgFunc_Nvis(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int nvisv=READ_BYTE();
	if (nvisv > 0)
		b_Nvis = true;
	else
		b_Nvis = false;

	return 1;
}

int CSGTCViewport:: MsgFunc_Progress(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_progressbar=READ_BYTE();
    Total = READ_BYTE();

	for (int i=0; i<28; i++)
		Change[i] = READ_BYTE();

	WP_Reset = READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_Gtickets(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	G_tickets=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_Ttickets(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	T_tickets=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_HideHud(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	float temp=READ_SHORT();

	return 1;
}

int CSGTCViewport:: MsgFunc_SubModel(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_SubModel=READ_SHORT();
	return 1;
}

int CSGTCViewport:: MsgFunc_HasKey(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_HasKey=READ_SHORT();
	return 1;
}

int CSGTCViewport:: MsgFunc_Reset(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int t_Id = READ_SHORT();
	int Personal = READ_BYTE();
/*
	for ( int i = 1; i <= v_nbPortrait; i++ )
		v_portraits[i]->SetVisible( false );
	
	v_nbPortrait = 0;
*/
	if (!Personal)
        ClearPort();
	else
		ClearPortId(t_Id);

	char hz[256]= "customcolor";
    sprintf(hz, "%s %d\n", hz, cust_color->value);
    gEngfuncs.pfnClientCmd(hz);

	return 1;
}

int CSGTCViewport:: MsgFunc_TogglePor(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
    
	showportrait->value = !showportrait->value;
	return 1;
}

int CSGTCViewport::MsgFunc_Blip(const char *pszName,  int iSize, void *pbuf )
{
    BEGIN_READ( pbuf, iSize );
    int img = READ_BYTE();
    int xm_cord = READ_COORD();
    int ym_cord = READ_COORD();
    int i = 1;
    bool setup_ok = false;

   	while( i <= 255 )
	{
        i++;
        if (code[i] == 0 && !setup_ok)
		{
			code[i] = img;
			x_cord[i] = xm_cord;
			y_cord[i] = ym_cord;
            timestay[i] = 255;
			setup_ok = true;
		}
	}

	return 1;
}

int CSGTCViewport::MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_roundTime = READ_SHORT();
	
	v_roundStart = gEngfuncs.GetClientTime();

	SetTimeState( READ_BYTE() );

	return 1;
}

int CSGTCViewport::MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	if (gViewPort)
		gViewPort->ResetDeadCol();
	v_paralized=0;
	for (int i=0; i<=255; i++)
		gEngfuncs.pEfxAPI->R_DecalRemoveAll( i );
	
	for ( i=1; i <= v_nbPortrait; i++ )
		v_portraits[i]->SetVisible( false );

	v_nbPortrait = 0;

	return 1;
}

int CSGTCViewport::MsgFunc_ZatTouch(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize);
	v_paralized=1;
	v_paralizedTime=gEngfuncs.GetClientTime();
	return 1;
}

CPortrait::CPortrait( int p_portrait, int p_x, int p_y )
{
	v_portrait = p_portrait;
	
	v_xPos = p_x;
	v_yPos = p_y;
}

int CPortrait::Init( void )
{
	m_iFlags |= HUD_ACTIVE;
	v_vie=0;
//	gHUD.AddHudElem(this);

	return 1;
}

int CPortrait::VidInit( void )
{
	m_HudPortrait=getSpriteByPortrait( v_portrait );
	m_prcspr = &gHUD.GetSpriteRect( m_HudPortrait );
/*
	int t_sprite=gHUD.GetSpriteIndex( "zat_touch" );
	m_rcZatTouched = &gHUD.GetSpriteRect( t_sprite );
	m_ZatTouched = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "drugs" );
	m_rcDrugs = &gHUD.GetSpriteRect( t_sprite );
	m_Drugs = gHUD.GetSprite( t_sprite );*/
	return 1;
}

int CPortrait::Draw( float flTime )
{
	return 0;
}

int CPortrait::ChangePortrait( int p_portrait )
{
	v_portrait = p_portrait;
	return VidInit();
}

void CPortrait::SetVisible( bool p_valeur )
{
	v_isVisible=p_valeur;
	if (!v_isVisible)
		m_HudPortrait = 0;
	else
		VidInit();
}

void CSGTCViewport::DrawPortCell(int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special, int xPos, int yPos, int Number, bool FaceOnly)
{
	m_HudPortrait=getSpriteByPortrait( portrait );
	m_prcspr = &gHUD.GetSpriteRect( m_HudPortrait );
/*
	int t_sprite=gHUD.GetSpriteIndex( "zat_touch" );
	m_rcZatTouched = &gHUD.GetSpriteRect( t_sprite );
	m_ZatTouched = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "drugs" );
	m_rcDrugs = &gHUD.GetSpriteRect( t_sprite );
	m_Drugs = gHUD.GetSprite( t_sprite );
*/
	int rr, gg, bb;
	int rmx=0, gmx=0, bmx=0;

    switch (b)
	{
	   case 0:  rmx = 168; gmx = 211; bmx = 255; break; //normal
	   case 1:  rmx = 255; gmx = 0;   bmx = 0;   break; //
	   case 2:  rmx = 255; gmx = 130; bmx = 0;   break; //
	   case 3:  rmx = 255; gmx = 255; bmx = 0;   break; //
	   case 4:  rmx = 130; gmx = 255; bmx = 0;   break; //
	   case 5:  rmx = 0;   gmx = 255; bmx = 0;   break; //
	   case 6:  rmx = 0;   gmx = 255; bmx = 130; break; //
	   case 7:  rmx = 0;   gmx = 255; bmx = 255; break; //
	   case 8:  rmx = 0;   gmx = 130; bmx = 255; break; //
	   case 9:  rmx = 0;   gmx = 0;   bmx = 255; break; //
	   case 10: rmx = 130; gmx = 0;   bmx = 255; break; // 
	   case 11: rmx = 255; gmx = 0;   bmx = 255; break; //
	   case 12: rmx = 255; gmx = 0;   bmx = 130; break; //
	   case 13: rmx = 120; gmx = 175; bmx = 80;  break; //
	   case 14: rmx = 160; gmx = 120; bmx = 130; break; //
	   case 15: rmx = 255; gmx = 255; bmx = 255; break; //
	   case 16: rmx = 255; gmx = 128; bmx = 255; break; //
	   case 17: rmx = 128; gmx = 128; bmx = 64;  break; //
	   case 18: rmx = 128; gmx = 128; bmx = 128; break; //
	}
    
	if (rmx+gmx+bmx == 0)
	{rmx = 168; gmx = 211; bmx = 255;}

	if (FaceOnly)
	{rmx = 0; gmx = 0; bmx = 0;}

	gHUD.DrawHudString(xPos, yPos - 16, xPos + 72, name, rmx, gmx, bmx );

	m_PortSpr = gHUD.GetSprite( m_HudPortrait );
	int a=125;
	
	int setting[10];
	for (int u=0; u <= 10; u++)
		setting[u]=0;

	rr=gg=bb=a;
	int temp = r;
    
	//decode
	if (temp >= 192)
	{
        setting[5] = 2;
		temp -= 192;
	}
	if (temp >= 96)
	{
        setting[5] = 1;
		temp -= 96;
	}
    if (temp >= 48)
	{
        setting[4] = 1;
		temp -= 48;
	}
    if (temp >= 24)
	{
        setting[3] = 2;
		temp -= 24;
	}
    if (temp >= 12)
	{
        setting[3] = 1;
		temp -= 12;
	}
    if (temp >= 6)
	{
        setting[2] = 1;
		temp -= 6;
	}
    if (temp >= 3)
	{
        setting[1] = 1;
		temp -= 3;
	}
    if (temp >= 2)
	{
        setting[0] = 1;
		temp -= 2;
	}
	//end decode

	if (hp > 0)
	{
	if (setting[3] == 2)
	{ 
		if (Pit[Number] > 5)
		{rr = 243; gg = 183; bb = 0;}
		else
		{rr = 255; gg = 213; bb = 83;}
		
		Pit[Number]++;

		if (Pit[Number] > 10)
			Pit[Number] = 0;
	}

	if (setting[3] == 1)
	{
		rr = gg = bb = Pit2[Number];
		if (Pit2[Number] > 50)
			Pit2[Number]-=2;
	}
	else
	{
		if (Pit2[Number] < 125)
		{
			rr = gg = bb = Pit2[Number];
			Pit2[Number]+=2;
		}
	}

	if (setting[2])
	{ rr = 120; gg = 120; bb = 50;}
	}

	if (hp < 1)
	{gg=0; bb=0;}

	SPR_Set(m_PortSpr, rr, gg, bb );
	m_prcspr->top = 64;
	m_prcspr->bottom = 64;
	SPR_DrawAdditive( 0, xPos, yPos, m_prcspr);


	if (hp > 0)
	{
    if (setting[0])
	{
			SPR_Set(m_ZatTouched, 0, 130, 256 );
			SPR_DrawAdditive( 0, xPos, yPos, m_rcZatTouched);
	}
	else if (setting[1])
	{
			SPR_Set(m_Drugs, 190, 0, 190 );
			SPR_DrawAdditive( 0, xPos, yPos, m_rcDrugs);
	}
	}
	
	int lr, lg, lb;
	float w = hp /100;
	w=(w>1) ? 1 : w;
	w=(w<0) ? 0 : w;
	
	if (setting[4] || hp < 1)
	{lr=120; lg=0; lb=0;}
	else
	{lr=120; lg=120; lb=120;}

	if (!FaceOnly)
	{
	if (setting[5] == 1)
        FillRGBA(xPos, yPos+64+4-4, 64, 2, 255,255, 0, 255);
    else if (setting[5] == 2)
		FillRGBA(xPos, yPos+64+4-4, 64, 2, 0,130, 50, 255);

	FillRGBA(xPos, yPos+64+4-2, 64, 2, lr,lg, lb, 255);
	FillRGBA(xPos, yPos+64+4+4, 64, 2, lr,lg, lb, 255);

	FillRGBA(xPos, yPos+64+4, 64, 4, 30,30, 30, 255);
	if ( int(w*64)>0 )
		FillRGBA(xPos, yPos+64+4, w*64, 4, 220-(220 * w),220 * w , 0, 255);
	}
}
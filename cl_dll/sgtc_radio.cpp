#include "vgui_int.h"
#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"

#define SG_RADIO_BUTTON_X			XRES(80)
#define SG_RADIO_BUTTON_Y			YRES(20)


char *sRadioMessages[] = 
{
	"#RadioBouton00",
	"#RadioBouton01",
	"#RadioBouton02",
	"#RadioBouton03",
	"#RadioBouton04",
	"#RadioBouton05",
	"#RadioBouton06",
	"#RadioBouton07",
	"#RadioBouton08",
	"#RadioBouton09",
	"#RadioBouton10",
	"#RadioBouton11",
	"#RadioBouton12",
	"#RadioBouton13",
	"#RadioBouton14",
	"#RadioBouton15",
	"#RadioBouton16",
	"#RadioBouton17",
	"#RadioBouton18",
	"#RadioBouton19",
	"#RadioBouton20",
	"#RadioBouton21",
	"#RadioBouton22",
	"#RadioBouton23",
	"#RadioBouton24",
	"#RadioBouton25",
	"#RadioBouton26",
	"#RadioBouton27",
	"#RadioBouton28",
	"#RadioBouton29",
};

void CSGTCRadioButton::paint()
{
	// Make the sub label paint the same as the button
	if ( m_pSubLabel )
	{
		if ( isSelected() )
			m_pSubLabel->PushDown();
		else
			m_pSubLabel->PushUp();
	}

	// draw armed button text in white
	if ( isArmed() )
	{
		setFgColor( 148, 106, 95, 0 );
	}
	else
	{
		setFgColor( 128,128,128, 0 );
	}
	
	Button::paint();
}

void CSGTCRadioButton::paintBackground()
{
	if ( isArmed() )
	{
		// Orange highlight background
		drawSetColor( 0, 0, 255, 125 );
		drawFilledRect(0,0,_size[0],_size[1]);
	}

	// Orange Border
	drawSetColor( 0, 0, 255, 125 );
	drawOutlinedRect(0,0,_size[0],_size[1]);
}


CSGTCRadioMenu::CSGTCRadioMenu( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{
	char sz[256];
	for (int i=0; i<3; i++ )
	{
		for (int j=0; j<10; j++ )
		{
			//sprintf( sz, "Jaffa Kree %d, %d", i, j );
			m_pRadioButton[i][j]=new CSGTCRadioButton(CHudTextMessage::BufferedLocaliseTextString( sRadioMessages[i*10+j]), i*SG_RADIO_BUTTON_X, j*SG_RADIO_BUTTON_Y, SG_RADIO_BUTTON_X, SG_RADIO_BUTTON_Y );
			m_pRadioButton[i][j]->setParent( this );
			
			sprintf( sz, "radio %d", i*10+j );
			m_pRadioButton[i][j]->addActionSignal( new CMenuHandler_StringCommand( sz ) );
			m_pRadioButton[i][j]->setTextAlignment( vgui::Label::a_center );
			m_pRadioButton[i][j]->setContentAlignment( vgui::Label::a_center );
			
			char *temp=CHudTextMessage::BufferedLocaliseTextString( sRadioMessages[i*10+j]);
			m_pRadioButton[i][j]->setVisible( temp[0] != '#' );
		}
	}
	//setBgColor( 0, 0, 0, 0);
	//gEngfuncs.Con_Printf( "Bouton %d, %d", i+1, 10 );

}

void CSGTCRadioMenu::Initialize( void )
{

}	

void CSGTCRadioMenu::Update( void )
{
	char sz[256];
	sprintf( sz, "client %d", clindex );
	gEngfuncs.pfnClientCmd(sz);
	for (int i=0; i<3; i++ )
	{
		for (int j=0; j<10; j++ )
		{
			//if ((CHudTextMessage::BufferedLocaliseTextString( sRadioMessages[i*10+j]))[0] != "#" )
			char *temp=CHudTextMessage::BufferedLocaliseTextString( sRadioMessages[i*10+j]);
			//gEngfuncs.Con_Printf( "caractere \'%s\'\n", temp[0]);
			//if (CHudTextMessage::BufferedLocaliseTextString( sRadioMessages[i*10+j])==sRadioMessages[i*10+j])

			m_pRadioButton[i][j]->setVisible( temp[0] != '#' );
			m_pRadioButton[i][j]->setArmed( false );
		}
	}
	setPos( x_radio, y_radio );
}

//=====================================
// Key inputs
bool CSGTCRadioMenu::SlotInput( int iSlot )
{
	return true;
}

void CSGTCRadioMenu::Open( void )
{
	Update();
	CMenuPanel::Open();
}

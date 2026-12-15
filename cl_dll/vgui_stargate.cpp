#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"
#include <VGUI_TextImage.h>

#define TEAMMENU_TITLE_X				XRES(40)
#define TEAMMENU_TITLE_Y				YRES(32)
#define TEAMMENU_TOPLEFT_BUTTON_X		XRES(40)
#define TEAMMENU_TOPLEFT_BUTTON_Y		YRES(80)
#define TEAMMENU_BUTTON_SIZE_X			XRES(124)
#define TEAMMENU_BUTTON_SIZE_Y			YRES(24)
#define TEAMMENU_BUTTON_SPACER_Y		YRES(8)
#define TEAMMENU_WINDOW_X				XRES(40)
#define TEAMMENU_WINDOW_Y				YRES(40)
#define TEAMMENU_WINDOW_SIZE_X			XRES(560)
#define TEAMMENU_WINDOW_SIZE_Y			YRES(360)
#define TEAMMENU_WINDOW_TITLE_X			XRES(16)
#define TEAMMENU_WINDOW_TITLE_Y			YRES(16)
#define TEAMMENU_WINDOW_TEXT_X			XRES(16)
#define TEAMMENU_WINDOW_TEXT_Y			YRES(48)
#define TEAMMENU_WINDOW_TEXT_SIZE_Y		YRES(296)
#define TEAMMENU_WINDOW_INFO_X			XRES(16)
#define TEAMMENU_WINDOW_INFO_Y			YRES(234)
#define TEAMMENU_IMAGE_SIZE_X			400
#define TEAMMENU_IMAGE_SIZE_Y   		104

CStargateMenu :: CStargateMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
		// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
	SchemeHandle_t hTeamInfoText = pSchemes->getSchemeHandle( "Team Info Text" );

	// get the Font used for the Titles
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	int r, g, b, a;

	// Create the Info Window

	Back[0] = new TextPanel( "", 21, 21, ScreenWidth - (21*2), ScreenHeight - 60);
    Back[0]->setParent( this );
	Back[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Back[0]->setBgColor( 0, 0, 0, 0);

	m_pTeamWindow  = new CTransparentPanel( 255, TEAMMENU_WINDOW_X, TEAMMENU_WINDOW_Y+90, TEAMMENU_WINDOW_SIZE_X, TEAMMENU_WINDOW_SIZE_Y -50);
	m_pTeamWindow->setParent( this );
	m_pTeamWindow->setBorder( new LineBorder( Color(0, 0, 255, 0) ) );

	m_Title_image = new CImageLabel( "title", (ScreenWidth/2)-(TEAMMENU_IMAGE_SIZE_X/2), 35);
	m_Title_image->setParent( this );
	m_Title_image->setVisible( true );	
	m_Title_image->setPos( (ScreenWidth/2)-(TEAMMENU_IMAGE_SIZE_X/2), 35 );

	m_pServerTitle = new Label( "", TEAMMENU_WINDOW_TITLE_X, TEAMMENU_WINDOW_TITLE_Y-10);
	m_pServerTitle->setFont( pTitleFont ); 
	m_pServerTitle->setParent( m_pTeamWindow );
	m_pServerTitle->setFgColor( 85, 115, 185, 0 );
	m_pServerTitle->setBgColor( 0, 0, 0, 255);
	m_pServerTitle->setContentAlignment( vgui::Label::a_west );

	m_pMapTitle = new Label( "", TEAMMENU_WINDOW_TITLE_X, TEAMMENU_WINDOW_TITLE_Y +40);
	m_pMapTitle->setFont( pTitleFont ); 
	m_pMapTitle->setParent( m_pTeamWindow );
	m_pMapTitle->setFgColor( 85, 115, 185, 0 );
	m_pMapTitle->setBgColor( 0, 0, 0, 255);
	m_pMapTitle->setContentAlignment( vgui::Label::a_west );

	// Create the Scroll panel
	m_pScrollPanel = new CTFScrollPanel( TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_Y +45, TEAMMENU_WINDOW_SIZE_X - (TEAMMENU_WINDOW_TEXT_X * 2), TEAMMENU_WINDOW_TEXT_SIZE_Y -90);
	m_pScrollPanel->setParent(m_pTeamWindow);
	m_pScrollPanel->setScrollBarVisible( false, false );
	m_pScrollPanel->validate();
/*
	m_pTextWindow  = new CTransparentPanel( 255, TEAM_MENU_WINDOW_SIZE_X - TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_Y +45, TEAMMENU_WINDOW_SIZE_X - (TEAMMENU_WINDOW_TEXT_X * 2), TEAMMENU_WINDOW_TEXT_SIZE_Y );
	m_pTextWindow->setParent( this );
	m_pTextWindow->setBorder( new LineBorder( Color(0, 0, 255, 0) ) );
*/
	// Create the Map Briefing panel
	m_pBriefing = new TextPanel("", 0,0+45, TEAMMENU_WINDOW_SIZE_X - TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_SIZE_Y-90);
	m_pBriefing->setParent( m_pScrollPanel->getClient() );
	m_pBriefing->setFont( pSchemes->getFont(hTeamWindowText) );
	m_pBriefing->setFgColor( 85, 115, 185, 0 );
	pSchemes->getBgColor( hTeamWindowText, r, g, b, a );
	m_pBriefing->setBgColor( r, g, b, a );

	m_pBriefing->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("#objectif_manquant") );

	if (ScreenWidth < 1024)
		m_pOkButton = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "#Ok" ), XRES(640/2)-XRES(124/2), YRES(480)-YRES(40)-YRES(24/2) + 5, TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y - 10);
    else
	    m_pOkButton = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "#Ok" ), XRES(640/2)-XRES(124/2), YRES(480)-YRES(40)-YRES(24/2), TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y);

	m_pOkButton->setParent( this );
	m_pOkButton->addActionSignal( new CMenuHandler_TextWindow(11/*HIDE_TEXTWINDOW*/) );

	Initialize();
}

void CStargateMenu :: Initialize( void )
{

	m_bUpdatedMapName = false;
	m_pScrollPanel->setScrollValue( 0, 0 );
	setVisible( false );
}

bool CStargateMenu :: SlotInput( int iSlot )
{
	/*if (iSlot!=12)
		return false;*/
	
	if (iSlot == 12 ) 
	{	
		gViewPort->HideTopMenu();
		gViewPort->ShowVGUIMenu( 11 );
	}
	return true;
}

void CStargateMenu :: Update( void )
{
	if (gViewPort->m_szServerName)
	{
		char szl[MAX_SERVERNAME_LENGTH + 16];
		sprintf(szl, "%s", gViewPort->m_szServerName );
		m_pServerTitle->setText(szl);
	}

	m_pOkButton->setArmed( false );
	// Set the Map Title
	if (!m_bUpdatedMapName)
	{
		const char *level = gEngfuncs.pfnGetLevelName();
		if (level && level[0])
		{
			char sz[256]; 
			char szTitle[256]; 
			char *ch;

			// Update the level name
			strcpy( sz, level );
			ch = strchr( sz, '/' );
			if (!ch)
				ch = strchr( sz, '\\' );
			strcpy( szTitle, ch+1 );
			ch = strchr( szTitle, '.' );
			*ch = '\0';
			m_pMapTitle->setText( szTitle );
			*ch = '.';

			// Update the map briefing
			strcpy( sz, level );
			ch = strchr( sz, '.' );
			*ch = '\0';
			strcat( sz, ".txt" );
			char *pfile = (char*)gEngfuncs.COM_LoadFile( sz, 5, NULL );
			if (pfile)
			{
				m_pBriefing->setText( pfile );

				// Get the total size of the Briefing text and resize the text panel
				int iXSize, iYSize;
				m_pBriefing->getTextImage()->getTextSize( iXSize, iYSize );
				m_pBriefing->setSize( iXSize, iYSize );
			}

			m_bUpdatedMapName = true;
		}
	}

	m_pScrollPanel->validate();
}

void CStargateMenu::Open( void )
{
	Update();
	CMenuPanel::Open();
}

void CStargateMenu::paintBackground()
{
	// make sure we get the map briefing up
	if ( !m_bUpdatedMapName )
		Update();

	CMenuPanel::paintBackground();
}

CUnasMenu :: CUnasMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
		// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
	SchemeHandle_t hTeamInfoText = pSchemes->getSchemeHandle( "Team Info Text" );

	// get the Font used for the Titles
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	int r, g, b, a;

	// Create the title
	Label *pLabel = new Label( "", TEAMMENU_TITLE_X, TEAMMENU_TITLE_Y );
	pLabel->setParent( this );
	pLabel->setFont( pTitleFont );
	pSchemes->getFgColor( hTitleScheme, r, g, b, a );
	pLabel->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hTitleScheme, r, g, b, a );
	pLabel->setBgColor( r, g, b, a );
	pLabel->setContentAlignment( vgui::Label::a_west );
	pLabel->setText(gHUD.m_TextMessage.BufferedLocaliseTextString("Choisissez votre race"));

	m_pRaceButton[1] = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "Unas" ), TEAMMENU_TOPLEFT_BUTTON_X, TEAMMENU_TOPLEFT_BUTTON_Y, TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y);
	m_pRaceButton[1]->setParent( this );
	m_pRaceButton[1]->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pRaceButton[1]->addActionSignal( new CMenuHandler_StringCommandWatch( "jointeam 1", true ) );
	m_pRaceButton[1]->setBoundKey('1');
	

	m_pRaceButton[2] = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "Marines" ), TEAMMENU_TOPLEFT_BUTTON_X, TEAMMENU_TOPLEFT_BUTTON_Y + TEAMMENU_BUTTON_SIZE_Y + TEAMMENU_BUTTON_SPACER_Y, TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y);
	m_pRaceButton[2]->setParent( this );
	m_pRaceButton[2]->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pRaceButton[2]->addActionSignal( new CMenuHandler_StringCommandWatch( "jointeam 2", true ) );
	m_pRaceButton[2]->setBoundKey('2');


	m_pSpectateButton = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "Nox" ), TEAMMENU_TOPLEFT_BUTTON_X, TEAMMENU_TOPLEFT_BUTTON_Y + 5*(TEAMMENU_BUTTON_SIZE_Y + TEAMMENU_BUTTON_SPACER_Y), TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y);
	m_pSpectateButton->setParent( this );
	m_pSpectateButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pSpectateButton->addActionSignal( new CMenuHandler_StringCommandWatch( "spectate", true ) );
	m_pSpectateButton->setBoundKey( '6' );
	
}

void CUnasMenu :: Initialize( void )
{
	setVisible( false );
}
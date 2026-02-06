#if !defined(STYLE_CTRLS_BASE_H)
#define STYLE_CTRLS_BASE_H

#include "ExtCtrlsDef.h"
#if !defined(_GDIPLUS_H)
#include "gdiplus.h"
#pragma comment(lib, "gdiplus.lib")
#endif
#include <vector>
#include <Specstrings.h>

namespace StyleCtrls
{
	using namespace Gdiplus;
	using namespace std;
	//**Style Enum//////////////////////////////////
	enum LayerTypes
	{
		// fill types
		SOLID = 0,	RADIAL,	BIGRAD,	TRIGRAD, WRAP,
		// special case types
		IMAGE,	STRING,	EFFECTSTRING, REGIONBLUR, SETSMOOTH, RESTORESMOOTH, APPLYXFORM,
		// some edge functions
		TOP_EDGE, LEFT_EDGE, RIGHT_EDGE, BOTTOM_EDGE, TOP_EDGE_BEVEL, LEFT_EDGE_BEVEL, RIGHT_EDGE_BEVEL, BOTTOM_EDGE_BEVEL,
		// region and clip types
		CREATERGN, COMBINEMOD, COMBINENEW, APPLYCLIP, RESTORECLIP
	};

	// border styles
	enum LayerShapes
	{
		UNDEFINED = 0, RECTANGLE, ROUNDRECT, ELLIPSE, TRANSITION
	};

	// gradient styles, these map to GDI+ LinearGradientMode
	enum GradientStyles
	{
		HORIZ = 0, VERT, DIAGF,	DIAGB
	};

	// font styles, these map to GDI+ FontStyle
	enum FontStyles
	{
		FONT_REG = 0, FONT_BOLD = 1, FONT_ITALIC = 2, FONT_BOLDITALIC = 3, FONT_UNDERLINE = 4,
		FONT_STRIKEOUT = 8
	};

	// clip types, these map to GDI+ CombineMode
	enum ClipTypes
	{
		REPLACE = 0, INTERSECT, UNION, XOR, EXCLUDE, COMPLEMENT
	};

	// string alignment modes, the first 3 map to GDI+ StringAlignment
	enum StringAlign
	{
		ALIGN_NEAR = 0,	ALIGN_CENTER, ALIGN_FAR		
	};

	// wrap modes, these map to GDI+ WrapMode
	enum WrapModes
	{
		TILE = 0, FLIPX, FLIPY, FLIPXY, CLAMP
	};

	// smoothing modes, these map to GDI+ SmoothingMode
	enum SmoothModes
	{
		INVALID = -1,
		DEFAULT = 0, HIGHSPEED, HIGHQUALITY, NONE, ANTIALIAS,
	};

	// transformations
	enum LayerXForms
	{
		NOXFORM = 0, LIGHTEN, GRAYSCALE
	};

	enum StringEffects
	{
		OUTLINE,
	};
	/////////////////////////////////////////////////////////////////


	//**Style Color//////////////////////////////////
	enum RGBColors
	{
		AliceBlue = 0x00FFF8F0,
		AntiqueWhite = 0x00D7EBFA,
		Aqua = 0x00FFFF00,
		Aquamarine = 0x00D4FF7F,
		Azure = 0x00FFFFF0,
		Beige = 0x00DCF5F5,
		Bisque = 0x00C4E4FF,
		Black = 0x00000000,
		BlanchedAlmond = 0x00CDEBFF,
		Blue = 0x00FF0000,
		BlueViolet = 0x00E22B8A,
		Brown = 0x002A2AA5,
		BurlyWood = 0x0087B8DE,
		CadetBlue = 0x00A09E5F,
		Chartreuse = 0x0000FF7F,
		Chocolate = 0x001E69D2,
		Coral = 0x00507FFF,
		CornflowerBlue = 0x00ED9564,
		Cornsilk = 0x00DCF8FF,
		Crimson = 0x003C14DC,
		Cyan = 0x00FFFF00,
		DarkBlue = 0x008B0000,
		DarkCyan = 0x008B8B00,
		DarkGoldenrod = 0x000B86B8,
		DarkGray = 0x00A9A9A9,
		DarkGreen = 0x00006400,
		DarkKhaki = 0x006BB7BD,
		DarkMagenta = 0x008B008B,
		DarkOliveGreen = 0x002F6B55,
		DarkOrange = 0x00008CFF,
		DarkOrchid = 0x00CC3299,
		DarkRed = 0x0000008B,
		DarkSalmon = 0x007A96E9,
		DarkSeaGreen = 0x008BBC8F,
		DarkSlateBlue = 0x008B3D48,
		DarkSlateGray = 0x004F4F2F,
		DarkTurquoise = 0x00D1CE00,
		DarkViolet = 0x00D30094,
		DeepPink = 0x009314FF,
		DeepSkyBlue = 0x00FFBF00,
		DimGray = 0x00696969,
		DodgerBlue = 0x00FF901E,
		Firebrick = 0x002222B2,
		FloralWhite = 0x00F0FAFF,
		ForestGreen = 0x00228B22,
		Fuchsia = 0x00FF00FF,
		Gainsboro = 0x00DCDCDC,
		GhostWhite = 0x00FFF8F8,
		Gold = 0x0000D7FF,
		Goldenrod = 0x0020A5DA,
		Gray = 0x00808080,
		Green = 0x00008000,
		GreenYellow = 0x002FFFAD,
		Honeydew = 0x00F0FFF0,
		HotPink = 0x00B469FF,
		IndianRed = 0x005C5CCD,
		Indigo = 0x0082004B,
		Ivory = 0x00F0FFFF,
		Khaki = 0x008CE6F0,
		Lavender = 0x00FAE6E6,
		LavenderBlush = 0x00F5F0FF,
		LawnGreen = 0x0000FC7C,
		LemonChiffon = 0x00CDFAFF,
		LightBlue = 0x00E6D8AD,
		LightCoral = 0x008080F0,
		LightCyan = 0x00FFFFE0,
		LightGoldenrodYellow = 0x00D2FAFA,
		LightGray = 0x00D3D3D3,
		LightGreen = 0x0090EE90,
		LightPink = 0x00C1B6FF,
		LightSalmon = 0x007AA0FF,
		LightSeaGreen = 0x00AAB220,
		LightSkyBlue = 0x00FACE87,
		LightSlateGray = 0x00998877,
		LightSteelBlue = 0x00DEC4B0,
		LightYellow = 0x00E0FFFF,
		Lime = 0x0000FF00,
		LimeGreen = 0x0032CD32,
		Linen = 0x00E6F0FA,
		Magenta = 0x00FF00FF,
		Maroon = 0x00000080,
		MediumAquamarine = 0x00AACD66,
		MediumBlue = 0x00CD0000,
		MediumOrchid = 0x00D355BA,
		MediumPurple = 0x00DB7093,
		MediumSeaGreen = 0x0071B33C,
		MediumSlateBlue = 0x00EE687B,
		MediumSpringGreen = 0x009AFA00,
		MediumTurquoise = 0x00CCD148,
		MediumVioletRed = 0x008515C7,
		MidnightBlue = 0x00701919,
		MintCream = 0x00FAFFF5,
		MistyRose = 0x00E1E4FF,
		Moccasin = 0x00B5E4FF,
		NavajoWhite = 0x00ADDEFF,
		Navy = 0x00800000,
		OldLace = 0x00E6F5FD,
		Olive = 0x00008080,
		OliveDrab = 0x00238E6B,
		Orange = 0x0000A5FF,
		OrangeRed = 0x000045FF,
		Orchid = 0x00D670DA,
		PaleGoldenrod = 0x00AAE8EE,
		PaleGreen = 0x0098FB98,
		PaleTurquoise = 0x00EEEEAF,
		PaleVioletRed = 0x009370DB,
		PapayaWhip = 0x00D5EFFF,
		PeachPuff = 0x00B9DAFF,
		Peru = 0x003F85CD,
		Pink = 0x00CBC0FF,
		Plum = 0x00DDA0DD,
		PowderBlue = 0x00E6E0B0,
		Purple = 0x00800080,
		Red = 0x000000FF,
		RosyBrown = 0x008F8FBC,
		RoyalBlue = 0x00E16941,
		SaddleBrown = 0x0013458B,
		Salmon = 0x007280FA,
		SandyBrown = 0x0060A4F4,
		SeaGreen = 0x00578B2E,
		SeaShell = 0x00EEF5FF,
		Sienna = 0x002D52A0,
		Silver = 0x00C0C0C0,
		SkyBlue = 0x00EBCE87,
		SlateBlue = 0x00CD5A6A,
		SlateGray = 0x00908070,
		Snow = 0x00FAFAFF,
		SpringGreen = 0x007FFF00,
		SteelBlue = 0x00B48246,
		Tan = 0x008CB4D2,
		Teal = 0x00808000,
		Thistle = 0x00D8BFD8,
		Tomato = 0x004763FF,
		Transparent = 0x00FFFFFF,
		Turquoise = 0x00D0E040,
		Violet = 0x00EE82EE,
		Wheat = 0x00B3DEF5,
		White = 0x00FFFFFF,
		WhiteSmoke = 0x00F5F5F5,
		Yellow = 0x0000FFFF,
		YellowGreen = 0x0032CD9A,

		PureGreen = 0x0000FF00,
		DeepGreen = 0x0000C000

	};
	////////////////////////////////////////////////////////////////

	class EXT_API MemDC : public CDC
	{
	private:
		CDC*		m_pDC;			// CDC of passed in constructor
		CRect		m_rect;			// Rectangle of drawing area.
		BOOL		m_bPrintDC;		// True if printing
		BOOL		m_bCopyFirst;	// Copy existing on construction
		BOOL		m_bStorageDC;	// True if used for storing a bitmap
		CBitmap*	m_pOld;			// passed DC's bitmap
		CBitmap		m_bitmap;		// Offscreen bitmap
		BOOL		m_bCreated;		// TRUE after creation

	public:
		MemDC();
		MemDC(CDC* pDC, CRect rect, BOOL bCopyFirst = FALSE);
		~MemDC();

		// create a MemDC and copy the data
		void Create(CDC* pDC, CRect rect);
		void Init();
		Gdiplus::Bitmap* GetBitmap();

		// pointer operators
		MemDC* operator->()		{ return this; }
		operator MemDC*()		{ return this; }
	};

	class EXT_API Border
	{

	public:
		Border();
		virtual ~Border();

		// base methods
		void GetPath(GraphicsPath *pPath, Rect r);
		void Draw(Graphics* pGraphics, Rect r, Color ulclr, Color brclr, int width);

		// round rectangle methods
		void GetRoundRectPath(GraphicsPath *pPath, Rect r);
		void FillRoundRect(Graphics* pGraphics, Rect r, Color color, int radius);
		void FillRoundRect(Graphics* pGraphics, Brush* pBrush, Rect r, Color border, int radius);
		void DrawRoundRect(Graphics* pGraphics, Rect r, Color color, int width);

		// rectangle methods
		void GetRectPath(GraphicsPath *pPath, Rect r);
		void DrawRect(Graphics* pGraphics, Rect r, Color ulclr, Color brclr, int width);

		// clip methods
		void SetBorderClip(Graphics* pGraphics, Rect rc, CombineMode = CombineModeReplace);

	public:
		Color		ulclr;			// border color or upper left color
		Color		brclr;			// bottom right color
		int			width;			// width of border
		int			radius;			// radius of border
		int			shape;			// border style
	};


	class EXT_API CGdiPlusBitmap
	{
	public:
		Gdiplus::Bitmap* m_pBitmap;

	public:
		CGdiPlusBitmap()							{ m_pBitmap = NULL; }
		CGdiPlusBitmap(LPCWSTR pFile)				{ m_pBitmap = NULL; Load(pFile); }
		virtual ~CGdiPlusBitmap()					{ Empty(); }

		void Empty()								{ delete m_pBitmap; m_pBitmap = NULL; }

		bool Load(LPCWSTR pFile)
		{
			Empty();
			m_pBitmap = Gdiplus::Bitmap::FromFile(pFile);
			return m_pBitmap->GetLastStatus() == Gdiplus::Ok;
		}

		operator Gdiplus::Bitmap*() const			{ return m_pBitmap; }
	};

	class EXT_API GResource : public CGdiPlusBitmap
	{
	protected:
		HGLOBAL m_hBuffer;

	public:
		GResource();
		GResource(LPCTSTR pName, LPCTSTR pType = RT_RCDATA, HMODULE hInst = NULL);
		GResource(UINT id, LPCTSTR pType = RT_RCDATA, HMODULE hInst = NULL);
		GResource(UINT id, UINT type, HMODULE hInst = NULL);
		virtual ~GResource();
		void Empty();
		bool Load(LPCTSTR pName, LPCTSTR pType = RT_RCDATA, HMODULE hInst = NULL);
		bool Load(UINT id, LPCTSTR pType = RT_RCDATA, HMODULE hInst = NULL);
		bool Load(UINT id, UINT type, HMODULE hInst = NULL);
	};

	class EXT_API Clr
	{
	public:
		Clr(Color color);
		Clr(COLORREF c);
		Clr(int a, COLORREF c);
		COLORREF GetRGB();
		ARGB Blend(const ARGB bg, const ARGB src);
		Color Blend(const Color other);

	public:
		Color value;
	};

	//////////////////////////////////////////////////////////////////////
	// This class allows the API to take arguments of CRect or Rect
	//////////////////////////////////////////////////////////////////////
	class EXT_API SRect
	{
	public:
		SRect(Rect r);
		SRect(CRect cr);
	public:
		Rect rect;
	};

	//////////////////////////////////////////////////////////////////////
	// This class allows the API to take arguments of CPoint or Point
	//////////////////////////////////////////////////////////////////////
	class EXT_API SPoint
	{
	public:
		SPoint(Point p);
		SPoint(CPoint cp);
	public:
		Point point;
	};

	///////////////////////////////////////////////////////////////////////////
	// This class contains the frame and all the layers, strings and images
	///////////////////////////////////////////////////////////////////////////
	class EXT_API Layers
	{
	public:

		// constructors
		Layers();
		Layers(int alloc);
		~Layers();

		//==========================================================================================//
		//		The main paint function called by the Style class
		//==========================================================================================//
		void	PaintStack(MemDC* pDC, Graphics* pGraphics);
		void	PaintStaticStack(CDC* pDC, Graphics* pGraphics);	// future

		void	SetClipping(Graphics* pGraphics);
		void	RestoreClipping(Graphics* pGraphics);

		CDC*	GetDC() { return &m_dc; }

		// conversion function
		RectF	MakeRectF(Rect r) {
			RectF rf((float)r.X, (float)r.Y,
				(float)r.Width, (float)r.Height);
			return rf;
		}

	protected:

		Layers(const Layers& other);
		Layers& operator=(const Layers& other);

		void	Copy(const Layers& other);
		void	CopyLayers(const Layers& other);
		void	Init(int alloc = 10);

		void	MakeFrame(SRect rect);
		void	MakeFrameRgn();

		int		AddLayer();
		int		AddLayer(SRect sr, Clr clr);

		void	SetShape(int shape, int xradius = 0);
		void	Regenerate(int layerIdx = -1);

		void	Transform(int xform);

	public:

		typedef struct _OPERATION
		{
			Rect		lrect;

			Color		clr1;
			Color		clr2;
			Color		clr3;

			int			LayerType;
			int			LayerShape;

			union
			{
				int		width;
				int		gradMode;
				int		clipMode;
				int		imgIndex;
				int		strIndex;
			};

			REAL	rParams[3];
			int		rgnIndex[2];

			Region*		pRegion;

		} OPERATION;

		typedef struct _TEXTINFO
		{
			WCHAR		fname[32];
			PointF		foffset;
			int			align;
			int			fsize;
			int			fstyle;
			wstring		string;

			_TEXTINFO()
			{
				clear();
			}

			void clear()
			{
				::ZeroMemory(fname, sizeof(fname));
				align = 0;
				fsize = 0;
				fstyle = 0;
				string = _T("");
			}

		} TEXTINFO;

		typedef struct _IMAGEINFO
		{
			int			clip;
			int			xform;
			Point		destpt;
			Point		srcpt;
			UINT		resID;
			LPCTSTR		resType;
			GResource*	pImage;

		} IMAGEINFO;

		typedef struct _FRAME
		{
			Rect		frect;
			Region		clipRgn;

			Border		OuterBorder;
			Border		MiddleBorder;
			Border		InnerBorder;

			BOOL		bUseBitmap;

		} FRAME;

		///////////// data elements /////////////////

		FRAME		Frame;

		vector<OPERATION>					m_Layers;
		vector<OPERATION>::iterator			layer;
		vector<OPERATION>::const_iterator	clayer;

		vector<TEXTINFO>					m_Strings;
		vector<TEXTINFO>::iterator			wsIter;
		vector<TEXTINFO>::const_iterator	cwsIter;

		vector<IMAGEINFO>					m_Images;
		vector<IMAGEINFO>::iterator			image;
		vector<IMAGEINFO>::const_iterator	cimage;
		/////////////////////////////////////////////

	private:

		void PaintLayers();
		void PaintImage();
		void PaintString();
		void PaintEffectString();
		void PaintBorders();
		void PaintBar();

		void Fill(Brush* pBrush);
		void CombineRgns(Region* pRgn1, Region* pRgn2, int mode);
		void RegionBlur(Region* pRgn, int amount);
		void SigmoidBlur(Bitmap* pDst, Bitmap* pSrc, int amount);
		void FastBlur(Bitmap* pDst, Bitmap* pSrc, int amount);
		void GetPath(GraphicsPath* pPath);

		// pointer to the current Graphics object
		Graphics*	m_pGdi;

		// pointer to the current CDC object
		MemDC*		m_pDC;

		// pointer to the current layer
		OPERATION*	m_pLayer;

		// dc object holds the flattened stack
		CDC	m_dc;

		inline float Sigmoid(float x, float alpha, float beta, float gamma);
	};


	class EXT_API Stack : public Layers
	{
	public:
		Stack() {};
		virtual ~Stack(void) {};

		// constructors
		Stack(SRect rect);
		Stack(SRect rect, Clr clr);

		// operators
		Stack& operator=(const Stack& other);
		Stack& operator+=(const Stack& other);
		friend Stack operator+(const Stack& lhs, const Stack& rhs);

		int	 AddLayer();
		int  AddLayer(SRect sr, Clr clr);

		void	SetRect(SRect rect);
		void	SetPosition(int x, int y);
		void	SetShape(int shape, int xradius = 0);

		void	Regenerate(int layerIdx = -1);

		void	SetOuterBorder(int width, Clr clr);
		void	SetOuterBorder(int width, Clr clr, Clr brClr);

		void	SetMiddleBorder(int width, Clr clr);
		void	SetMiddleBorder(int width, Clr clr, Clr brClr);

		void	SetInnerBorder(int width, Clr clr);
		void	SetInnerBorder(int width, Clr clr, Clr brClr);

		int		FillSolid(Clr clr);
		int		FillSolid(SRect sr, Clr clr);

		int		FillRadial(Clr clr1, Clr clr2 = Clr(0, RGB(0, 0, 0)));
		int		FillRadial(SRect sr, Clr clr1, Clr clr2 = Clr(0, RGB(0, 0, 0)));

		int		FillGrad2(int style, Clr clr1, Clr clr2, float diffpt = 0.0);
		int		FillGrad2(SRect sr, int style, Clr clr1, Clr clr2, float diffpt = 0.0);

		int		FillGrad3(int style, Clr clr1, Clr clr2, Clr clr3, float diffpt = 0.5);
		int		FillGrad3(SRect sr, int style, Clr clr1, Clr clr2, Clr clr3, float diffpt = 0.5);

		int		FillBar(int type, int width, Clr tlclr, Clr brclr);
		int		FillBar(SRect sr, int type, int width, Clr tlclr, Clr brclr);

		int		FillBar(int type, int width, Clr clr1, Clr clr2, Clr clr3, float *profile);
		int		FillBar(SRect sr, int type, int width, Clr clr1, Clr clr2, Clr clr3, float *profile);

		int		FillWrap(int type, int width, Clr clr1, Clr clr2, Clr clr3);
		int		FillWrap(SRect sr, int type, int width, Clr clr1, Clr clr2, Clr clr3);

		int		FillBlur(int region, Clr clr, int amount);

		int		AddImage(SPoint dest, UINT id, LPCTSTR type, BOOL clip = FALSE,
			int xform = NOXFORM);

		int		AddImage(SPoint dest, SPoint src, UINT id, LPCTSTR type,
			BOOL clip = FALSE, int xform = NOXFORM);

		int		AddString(CString str, SPoint offset, Clr clr, int size = 12,
			int style = FONT_REG, WCHAR* name = L"Tahoma");

		int		AddAlignString(CString str, int alignment, SPoint offset, Clr clr, int size = 12,
			int style = FONT_REG, WCHAR* name = L"Tahoma");

		int		AddAlignString(SRect sr, CString str, int alignment, SPoint offset, Clr clr,
			int size = 12, int style = FONT_REG, WCHAR* name = L"Tahoma");

		int		AddEffectString(CString str, SPoint offset, int effect,
			int size, int style, WCHAR* name, Clr clr1, Clr clr2,
			int width1, Clr clr3 = Clr(0, RGB(0, 0, 0)), int width3 = 0);

		int		AddEffectString(SRect sr, CString str, SPoint offset, int effect,
			int size, int style, WCHAR* name, Clr clr1, Clr clr2,
			int width1, Clr clr3 = Clr(0, RGB(0, 0, 0)), int width3 = 0);

		int		CreateRgn(SRect sr, int shape = RECTANGLE);
		int		CombineRgnModify(int resultRgn, int combineRgn, int mode);
		int		CombineRgnCreate(int rgn1, int rgn2, int mode);
		int		RestoreClipRgn();
		int		ApplyClipRgn(int region);
		int		SetSmoothing(int mode);
		int		RestoreSmoothing();
		int		ApplyTransform(int xform);

	};

	class EXT_API Style
	{

	public:
		Style();
		virtual ~Style();

	public:
		int		AddStack(Stack& stack);
		void	PaintStyle(CDC* pDC, CRect rect);
		void	SetPosition(int x, int y);
		void	Regenerate();
		int		GetTopIndex();

		vector<Stack>			m_Stacks;
		vector<Stack>::iterator	stack;
	};


	class EXT_API VistaButton1
	{
	public:

		VistaButton1(CRect rect);
		~VistaButton1(void) {};

		Stack VBStd;
		Stack VBHot;
		Stack VBPress;
		Stack VBAlt;

	};

	class EXT_API VistaButton2
	{
	public:

		VistaButton2(CRect rect, Clr color);
		~VistaButton2(void) {};

		Stack VBStd;
		Stack VBHot;
		Stack VBPress;
		Stack VBAlt;
	};

	class EXT_API AquaButton
	{
	public:

		AquaButton(CRect rect, Clr base, Clr hot, Clr outerstroke, CString str, int size = 16);
		~AquaButton(void) {};

		Style Std;
		Stack StdStack;
		Style Hot;
		Style Press;
	};

	class EXT_API RaisedFrame
	{
	public:

		RaisedFrame(CRect rect, Clr base, Clr border, int width);
		~RaisedFrame(void) {};

		Stack RFrame;
	};

	class EXT_API RaisedBorder
	{
	public:

		RaisedBorder(CRect rect, Clr base, Clr border, int width);
		~RaisedBorder(void) {};

		Stack RBorder;
	};

	class EXT_API RaisedDlgFrame
	{
	public:

		RaisedDlgFrame(CRect drect, CRect crect, Clr base, Clr border, int width);
		~RaisedDlgFrame(void) {};

		Stack DlgFrame;
	};

}

#endif 
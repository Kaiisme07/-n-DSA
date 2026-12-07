#pragma once
#include <string>
//===================Danh sach CTHD===================
	struct cthd{
		char mavt[11];
		double soluong;
		double dongia, VAT;
	};
	struct nodecthd{
		cthd info;
		nodecthd *next = NULL;
	};
		typedef nodecthd CT_HOADON;
		
	
//=================Danh sach hoa don==================
	struct hoadon{
		char sohd[21];
		string ngaylaphd;
		char loai;
		CT_HOADON* dscthd = NULL;
	};
	struct nodehd{
		hoadon info;
		nodehd *next = NULL;
		bool daghi = false;
	};
		typedef nodehd HOADON;
	

//=================Danh sach Vat tu==================
	struct vattu{
		char mavt[11];
		string tenvt, dvt;
		double soluongton;
	};
	struct nodeVT{
		vattu info;
		nodeVT *pleft = NULL;
		nodeVT *pright =NULL;
	};
	typedef nodeVT VAT_TU;
	VAT_TU *root = NULL;
	
	
//==================Danh sach nhan vien===============
	struct nv{
		string manv, ho, ten, phai;
		HOADON *dshd = NULL;
	};
	struct ds_nv{
		nv *ds[500];
		int i = 0;
	};
	typedef ds_nv DS_NV;
	DS_NV x;
	

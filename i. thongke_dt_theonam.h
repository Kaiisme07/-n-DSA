//i/ Th?ng kê doanh thu c?a c?a hàng trong t?ng tháng thu?c 1 nam do user nh?p vào.
//			  B?NG TH?NG KÊ DOANH THU NAM ####
// 				THÁNG 		DOANH THU

// struct dt{
// 	float dt;
// 	string ngay;
// };

bool kiemtracungnam(string s, string nam){
	string d, m ,y;
	int i = 0;
	while(s[i] != '/'){
		d += s[i];
		i++;
	}	i++;

	while(s[i] != '/'){
		m += s[i];
	} i++;

	while(s[i] != '\0'){
		y += s[i];
		i++;
	} 
	int mang[3];
	mang[0] = stoi(d);
	mang[1] = stoi(m);
	mang[2] = stoi(y);
	
	if(mang[2] != nam) return 0;
	else{
	for(int j = 1; j <= 12; j++){
		if (mang[1] == j) return j;	
		}
	}
}

// int dem_sl_cthd(DSNV x ,string nam){
// int i = 0
// int cnt = 0;
// while(i < x.i){
// 	HOADON *hd = x.ds[i]->dshd;
// 	while(hd != NULL){
// 		if(kiemtracungnam(hd->info.ngaylaphd, nam)){
// 			CT_HOADON *ct = hd->info.dscthd;
// 			while(ct != NULL){
// 				cnt++;	
// 				ct = ct->next;
// 			}
// 		}
// 		hd = hd->next;
// 	}

// 	i++;
// }
// return cnt;
// }

string nam;
cout << "Nhap nam ban muon thong ke: "; 

cin.ignore();
getline(cin, nam); 
cout << endl;

cout << " B?NG TH?NG KÊ DOANH THU NAM " << nam << endl;

// int n = dem_sl_cthd(x, nam);
// dt *dsdt = new dt[n];

float dt[13];


int i = 0;
while(i < x.i){
	HOADON *hd = x.ds[i]->dshd;
	while(hd != NULL){
		int m = kiemtracungnam(hd->info.ngaylaphd, nam);
		if(m != 0){ 
			CT_HOADON *ct = hd->info.dscthd;
			if(dscthd != NULL){
			dt[m] += ct->info.soluong * ct->info.dongia
			*(100 + ct->info.VAT)/100;
			ct = ct->next;
			}
		}
	hd = hd->next;
	}
	i++;
}

cout <<"	Thang 		 Doanh thu" << endl;
for(int thang = 1; thang <= 12; thang++){
	cout <<"	"<< thang << " 		 " << dt[thang] << endl;
}




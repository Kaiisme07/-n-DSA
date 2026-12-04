
int sosanh_time(string a, string b){
	int i = 0;
	string d1, m1, y1;
    while(a[i] != '/'){
        d1 += a[i];
    	 i++;}
    i++;

    while(a[i] != '/'){
        m1 += a[i];
        i++;}
    i++;
    
    while(a[i] != '\0'){
        y1 += a[i];
        i++;}

    int mang1[3];
   	mang1[0] = stoi(d1);
    mang1[1] = stoi(m1);
    mang1[2] = stoi(y1);



	int j = 0;
	string d2, m2, y2;
    while(b[j] != '/'){
        d2 += b[j];
    	 j++;}
    j++;

    while(b[j] != '/'){
        m2 += b[j];
        j++;}
    j++;
    
    while(b[j] != '\0'){
        y2 += b[j];
        j++;}

    int mang2[3];
   	mang2[0] = stoi(d2);
    mang2[1] = stoi(m2);
    mang2[2] = stoi(y2);

	// tru?ng h?p ko cùng nam
	if(mang1[2] != mang2[2]){
		if(mang1[2] > mang2[2]) return 1;
		else if(mang1[2] < mang2[2]) return -1;
		else return 0;
	}

	//tru?ng h?p cùng nam
	else{
		// tru?ng h?p khác tháng
		if(mang1[1] != mang2[1]){
			if(mang1[1] > mang2[1]) return 1;
			else if(mang1[1] < mang2[1]) return -1;
			else return 0;
		}

		//tru?ng h?p cùng tháng
		else{
			// TH khác ngày
			if(mang1[0] != mang2[0]){
				if(mang1[0] > mang2[0]) return 1;
				else if(mang1[0] < mang2[0]) return -1;
				else return 0;
			}

			// TH cùng ngày
			else{
				return 0;
			}
		}
	}
}

float tongtrigiahd(HOADON *x){
	if(x->info.dscthd == NULL) return 0;
	else{
		CT_HOADON *head = x->info.dscthd;
		float tong = 0;
		while(head != NULL){
			tong += head->info.soluong * head->info.dongia *(100 + head->info.VAT)/100;
			
			head = head->next;
		}
		return tong;
	}
}

void thongkehd(DS_NV x){
	cout << "B?NG LI?T KÊ CÁC HÓA ÐON TRONG KHO?NG TH?I GIAN" << endl;
	string a, b;

	cout << "Tu ngay: "; getline(cin, a);
	while(true){
	if(kiemtra_ngay_hople(a)){
		break;
	}
}
	cout << " "; 
	
	cout << "Den ngay: "; getline(cin, b);
	while(true){
	if(kiemtra_ngay_hople(b))break;}
	cout << endl;

	if(sosanh_time(a, b) == 1){
    cout << "Khoang thoi gian khong hop le!";
    return;
}


	cout <<"SO HD " << "Ngay lap " << "Loai HD " << "Ho ten nv lap " 
	<< "Tri gia hoa don " << endl;
	
	int i = 0;
	while(i < x.i){
		HOADON *head = x.ds[i]->dshd;
		while(head != NULL){
			int kq1 = sosanh_time(head->info.ngaylaphd, a);
			int kq2 = sosanh_time(head->info.ngaylaphd, b);

		if(kq1 >= 0 && kq2 <= 0){
				cout << head->info.sohd << " ";
				cout << head ->info.ngaylaphd <<" ";
				cout << head->info.loai << " ";
				cout << x.ds[i]->ho << " " << x.ds[i]->ten << " ";
				cout << tongtrigiahd(head) << endl;
			}
			head = head->next;
		}
		i++;
	}
}

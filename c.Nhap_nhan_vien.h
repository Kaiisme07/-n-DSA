//======================= Nhap nhan vien ======================//

//C?p nh?p các nhân viên  d?a	 vào mã nhân viên, h?, tên không du?c r?ng.// 
//DSNV luôn có th? t? tang d?n theo mã nhân viên.//

// nhap ma nhan vien neu trung hoac rong thi bao loi va cho nhap lai
// neu khong thi nhap cac thanh phan con lai
// Cuoi cung chen vao dung vi tri 

bool kiemtra_ho_ten_rong(string ho, string ten){ // rong = 1 
    int i = 0;
    while(ho[i] != '\0'){ // duyet toan bo ho
        if(ho[i] != ' ' && ho[i] != '\t') return 0;
        i++;}

    int j = 0;
    while(ten[j] != '\0'){ // duyet toan bo ten
        if(ten[j] != ' ' && ten[j] != '\t') return 0;
        j++;    
    }
        return 1;
}


bool kiemtratrung(const DS_NV &x ,string ma){
    int k = 0;
    while(k < x.i){
        if(x.ds[k]->manv == ma)
        return 1;
        k++;
    }
    return 0;
}

void nhapnhanvien(DS_NV &x){
    if(x.i >= 500){
        cout << "So luong nhan vien da day!" << endl;
        return;
    }

    string ma;
    while(true){
    cout << "Nhap ma nhan vien: "; cin >> ma;  cin.ignore();  
    if(kiemtratrung(x ,ma)){
        cout << "Ma bi trung, Vui long nhap lai!" << endl;
    }
    else{
        break;
    }
}
        nv *p =  new nv;
        p->manv = ma;
        while(true){
        cout << "Nhap ho: "; getline(cin, p->ho);
        cout << "Nhap ten: ";getline(cin, p->ten);
            if(kiemtra_ho_ten_rong(p->ho, p->ten)){
                cout <<"Ho va ten khong duoc de trong, vui long nhap lai!" << endl;
            }
            else {
                break;
            }
        }
        getline(cin, p->phai);
    
    // chen vi tri
    // tim vi tri chen
    int v = 0;
    while(v < x.i  && x.ds[v]->manv < p->manv){
        v++;
    }
    // da tim duoc, doi cac phan tu phia sau sang phai 1 don vi
    
    int j = x.i; // x.i = 3 .  v = 1
    while(v < j){
        x.ds[j] = x.ds[j-1];
        j--;
    }    

    x.ds[v] = p;
    x.i++;
}





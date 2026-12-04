// e/ Lập hóa đơn nhập/Lập hóa đơn xuất: nhập vào số hóa đơn, ngày lập,
//      loại (chỉ nhận ký tự N hoặc X)
// . Sau đó, tiếp tục cho phép nhập các vật tư của hóa đơn đó;
//      Căn cứ vào loại hóa đơn, chương trình sẽ tự động cập nhật số lượng tồn. 

//  Lưu ý: - Nếu số lượng xuất không đủ hàng thì báo lỗi 
//              và in ra số lượng tồn hiện có trong kho;
//         - Chỉ được phép xóa vật tư đang lập của hóa đơn hiện tại. 
//              Khi hóa đơn đã ghi thì không được xóa các vật tư trong hóa đơn

nv *timnv(const DS_NV &x, string ma){
    int k = 0;
    while(k < x.i){
        if(x.ds[k]->manv == ma){
            return x.ds[k];
        }
        k++;
    }
    cout << "Nhan vien khong ton tai!" << endl;
    return NULL;
}

bool sosanhsohd(char a[], char b[]){
    int i = 0;
    while(a[i] == b[i] && a[i] != '\0' && b[i] != '\0'){
        i++;
    }
        return (a[i] == b[i]);
        
}  

bool kiemtratrungsohd(const DS_NV &x, char c[]){
    int  i = 0;
    bool trung = false;
    while(i < x.i){
        HOADON *tmp = x.ds[i]->dshd;
        while(tmp != NULL){
            if(sosanhsohd(tmp->info.sohd, c)){
                trung = true;
                break;
            } tmp = tmp->next;
        }
        if(trung){break;}
        i++;
    }
    return trung;
}



bool kiemtrasohdrong(const DS_NV &x, char c[]){
    int i = 0;
    while(c[i] != '\0'){
        if(c[i] != ' '){
            return false;
        }
        i++;
    }
        return true;
}

bool checktrung_mavt_trong_cthd(HOADON *x, char c[]){
    CT_HOADON *tmp = x->info.dscthd;
    while(tmp != NULL){
        if(sosanhma(tmp ,c) == 2){
            return 1;
        }
        tmp = tmp->next;
    }
    return 0;
}

int sosanhma(CT_HOADON *ct, char ma[]){
	int i = 0;
		while(ma[i] == ct->info.mavt[i] && ma[i] != '\0' && ct->info.mavt[i] != '\0'){
			i++;
		}
	if(ma[i] > ct->info.mavt[i]){
		return 1;
	}
	else if(ma[i] < ct->info.mavt[i]){
		return 0;
	}
	else{
		return 2;
	}
}



bool nam_nhuan(int year){
    return ((year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0))); 
}

bool kiemtra_ngay_hople(string s){
    
    string day, month, year;
    
    int i = 0;
    while(s[i] != '/'){
        day += s[i];
        i++;
    }
    i++;
    

    while(s[i] != '/'){
        month += s[i];
        i++;
    }
    i++;
    

    while(s[i] != '\0'){
        year += s[i];
        i++;
    }
    
    int d = stoi(day);
    int m = stoi(month);
    int y = stoi(year);
    

    if(y <= 0 || m <=0 || m > 12 || d < 1){
        return false;
    }
    else{
        int day_follow_theory;
        if(m == 2){
            if(nam_nhuan(y)){day_follow_theory = 29;}
            else day_follow_theory = 28;
        }
            else if(m == 1 || m == 3 || m == 5 || 
                m == 7 || m == 8 || m == 10 || m == 12) {day_follow_theory=31;}
            else{day_follow_theory = 30;}
            return (d <= day_follow_theory);
        }   
    }

int TimSoLuongTonKho( VAT_TU *root, char c[]){
    VAT_TU *tmp = TimVT(root, c);
    if(tmp == NULL) return 0;
    return tmp->info.soluongton;
}

void thaydoi_SL_TonKho(VAT_TU *&root, HOADON *hd){
    
    CT_HOADON *ct = hd->info.dscthd;

    while(ct != NULL){

    VAT_TU *tmp = TimVT(root, ct->info.mavt);
    if(tmp == NULL) return; // them cho chac chan boi vi ma k ton tai da dc ktra r
    if(hd->info.loai == 'X'){
        tmp->info.soluongton -= ct->info.soluong;
    }

    else{
        tmp->info.soluongton += ct->info.soluong;
     }

        ct = ct->next;
    }
}

void XoaVT_trong_CTHD(CT_HOADON *&ct, char ma[]){
    CT_HOADON *trc = NULL;
    CT_HOADON *tmp = ct;

    while(tmp != NULL){
        if(sosanhma(tmp, ma) == 2){
            if(trc == NULL){
                ct = tmp->next;
            }
            else{
                trc->next = tmp->next;
            }
            delete tmp;
            cout << "Da xoa vat tu!";
            return;
        }
        trc = tmp;
        tmp = tmp->next;
    }
    cout <<"Khong tim thay vat tu!";     
}

void GiaiPhongCTHD(CT_HOADON *&head){
    while(head != NULL){
        CT_HOADON *tmp = head;
        head = head->next;
        delete tmp;
    }
}

 void laphoadon(const DS_NV &x){
    string ma; cout <<"Nhap ma nhan vien lap hoa don: "<< endl;
    cin >> ma; cin.ignore();
        nv* p = timnv(x, ma);
        if(p == NULL) return;
        else{
            HOADON *hd = new HOADON;


            char so[21];
            while(true){
            cout << "Nhap so hoa don: "; cin.getline(so, 21);
                if(kiemtratrungsohd(x, so)){
                    cout << "So hoa don da ton tai!, vui long nhap lai" << endl;
                }
                else if(kiemtrasohdrong(x, so)){
                    cout << "So hoa don khong duoc de trong, vui long nhap lai!" << endl;
                }
                else {break;}
            }
            int i = 0;
            while(so[i] != '\0'){
                    hd->info.sohd[i] = so[i];
                    i++;}
                    hd->info.sohd[i] = '\0';
            


                cout << "Nhap ngay lap hoa don: ";
                getline(cin, hd->info.ngaylaphd);
                kiemtra_ngay_hople(hd->info.ngaylaphd);



            while(true){
                cout << "Nhap loai hoa don(N/X): ";
                cin >> hd->info.loai; 
                cin.ignore();

                 //kiểm tra nhập đúng kí tự không 
                    if(hd->info.loai != 'N' && hd->info.loai != 'X'){
                        cout << "Nhap sai loai, vui long nhap lai!"<<endl;
                    }
                    else break;}   

            
        char tieptuc;
                
        do{   
            char c[11];
            while(true){
            cout <<"Nhap ma vat tu cua hoa don muon them: "; 
            cin.getline(c, 11);

            // kiểm tra mã có tồn tại ko?
            if(TimVT(root, c) == NULL){
                cout <<"Ma vat tu khong ton tai, Vui long nhap lai!";       
            }
            // kiem tra mavt co bi trung khong?
            else if(checktrung_mavt_trong_cthd(hd, c)){
                cout <<"Ma bi trung, vui long nhap lai!" << endl;
            }
            else{break;}
            }
            

            CT_HOADON *ct = new CT_HOADON;


            int j = 0;
            while(c[j] != '\0'){
                ct->info.mavt[j] = c[j];
                j++;
            }
            ct->info.mavt[j] = '\0';
            
            while(true){
            cout << "Nhap so luong vat tu: "; cin >> ct->info.soluong;
            if(ct->info.soluong <= 0){
                cout <<"So luong phai lon hon 0";
            }

            else if(hd->info.loai == 'X' && ct->info.soluong>TimSoLuongTonKho(root, c)){
                    cout << "So luong con lai khong du de xuat!" << endl;
                    cout << "So luong hien tai: "<<TimSoLuongTonKho(root, c) << endl;
            }

            else{
                break;
            }
        }

            cout << "Nhap don gia vat tu: "; cin >> ct->info.dongia;
            cout << "Nhap %VAT: "; cin >> ct->info.VAT;


            
                
            if(hd->info.dscthd == NULL) hd->info.dscthd = ct;
            else{
                CT_HOADON *before = NULL;
                CT_HOADON *after = hd->info.dscthd;
                while(after != NULL && (sosanhma(after, c) == 1)){
                    before = after;
                    after = after->next;
                }

                if(before == NULL){
                    ct->next = after;
                    hd->info.dscthd = ct;
                }

                else{
                    ct->next = before->next;
                    before->next = ct;   
                }
            }    

        cout << "Ban co muon them vat tu ko? (Y/N)"; 
        cin >> tieptuc; 
        } while(tieptuc != 'N' && tieptuc != 'n');




        while(true){
        char xoa;
        cout <<"Ban co muon xoa vat tu nao khong? (Y/N)";
        cin >> xoa;
        
        if(xoa == 'Y' || xoa == 'y'){
            // xử lí xoá vật tư
            cout << "Nhap ma vat tu can xoa: ";
            char ma[11];
            cin.ignore();
            cin.getline(ma, 11);
                XoaVT_trong_CTHD(hd->info.dscthd, ma);
        }

        else{break;}        
        }

        // Kiểm tra hóa đơn có chi tiết vật tư hay không
    if(hd->info.dscthd == NULL){
        cout << "Hoa don phai co it nhat mot vat tu!" << endl;
        GiaiPhongCTHD(hd->info.dscthd);
        delete hd;
            return;
    }



        char xacnhan;
            cout << "Ban xac nhan them hoa don? (Y/N)";
            cin >> xacnhan;
            if(xacnhan == 'Y' || xacnhan == 'y'){
                hd->info.daghi = true;
                if(p->dshd == NULL){
                    p->dshd = hd;}

                else{
                    HOADON *tmp = p->dshd;
                while(tmp->next != NULL){
                    tmp = tmp->next;
                }
                    tmp->next = hd;}

                thaydoi_SL_TonKho(root, hd);}

            else{
                cout << "Hoa don chua duoc them!"<< endl;
                GiaiPhongCTHD(hd->info.dscthd);
                delete hd;
                return;} 

    }
}
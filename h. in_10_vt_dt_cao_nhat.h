 //h/ In 10 v?t tu có doanh thu cao nh?t trong 1 kho?ng th?i gian.


struct doanhthu {
    char mavt[11];
    float doanhthu;
};

int dem_sl_cthoadon(DS_NV x, string time1, string time2){
int i = 0;
int dem = 0;
	while(i < x.i){
		HOADON *hd = x.ds[i]->dshd;
		while(hd != NULL){
			int kq1 = sosanh_time(hd->info.ngaylaphd, time1);
			int kq2 = sosanh_time(hd->info.ngaylaphd, time2);
			
			if(kq1 >= 0 && kq2 <= 0 && (hd->info.loai == 'X' || hd->info.loai == 'x')){
				CT_HOADON *ct = hd->info.dscthd;
				while(ct != NULL){
					dem++;		
					ct = ct->next;
				}
			}

			hd = hd->next;
		}
		i++;
	}
		return dem;
}

bool kiem_tra_trung_mavt_voi_dsdt(doanhthu dsdt[], int dem ,char a[]){
	int i = 0;
	while(i < dem){
		if(sosanhchar(a, dsdt[i].mavt) == 0) return 1;
		i++;
	}
	return 0;
}

bool sosanh_doanhthu(float a, float b){
	return a > b;
}



void merge_doanhthu(doanhthu dsdt[], int left, int mid, int right){
		int i = left;
		int j = mid + 1;
		int k = 0; doanhthu *temp = new doanhthu[right - left + 1];

		while(i <= mid && j <= right){
			if(sosanh_doanhthu(dsdt[i].doanhthu, dsdt[j].doanhthu)){
				temp[k] = dsdt[i];
				k++;
				i++; 
			} 
			else{
				temp[k] = dsdt[j];
				k++;
				j++;
			}
		}

		while(i <= mid){
            temp[k] = dsdt[i];
            i++;
            k++;
        }

        while(j <= right){
            temp[k] = dsdt[j];
            j++;
            k++;
        }
    int x = 0;
    for(left; left <= right; left++){
        dsdt[left] = temp[x];
        x++;
    }
	delete[] temp;
}

void mergeSort_doanhthu(doanhthu dsdt[], int left, int right){
		if(left >= right) return;
		int mid = (left + right)/2;

		mergeSort_doanhthu(dsdt, left, mid);
		mergeSort_doanhthu(dsdt, mid+1, right);
		merge_doanhthu(dsdt, left, mid, right);
	}



void in_10_vt_dtcao(DS_NV x){
	string time1, time2;
	cout <<"Nhap khoang thoi gian!" << endl;
	while(true){
	cout << "Tu ngay: "; getline(cin, time1);
		if(kiemtra_ngay_hople(time1)){break;}
		else{
			cout <<"Ngay khong hop le, vui long nhap lai!";
		}	
	}

	while(true){
	cout << " Den ngay: " ;getline(cin, time2);
		if(kiemtra_ngay_hople(time2)){break;}
		else{
			cout <<"Ngay khong hop le, vui long nhap lai!";
		}
	}

	if(sosanh_time(time1, time2) == 1){
		cout <<"Ngay bat dau khong duoc lon hon ngay ket thuc!";
		return;
	}
	
	int n = dem_sl_cthoadon(x, time1, time2);
	if(n == 0){
		cout << "Khong co hoa don nao trong khoang thoi gian nay!"; return;
	}
	
	doanhthu *dsdt = new doanhthu[n];
	int dem = 0;
	
	int sl = 0;
	while(sl < x.i){
		HOADON *hd = x.ds[sl]->dshd;
		while(hd != NULL){
			int kq1 = sosanh_time(hd->info.ngaylaphd, time1);
			int kq2 = sosanh_time(hd->info.ngaylaphd, time2);
			
			if(kq1 >= 0 && kq2 <= 0 && (hd->info.loai == 'X' || hd->info.loai == 'x')){
			CT_HOADON *ct = hd->info.dscthd;
			while(ct != NULL){
				if(kiem_tra_trung_mavt_voi_dsdt(dsdt, dem, ct->info.mavt)){
					int j = 0;
					while(j < dem){
						if(sosanhchar(dsdt[j].mavt, ct->info.mavt) == 0){
							dsdt[j].doanhthu += ct->info.soluong * ct->info.dongia*(100 + ct->info.VAT)/100;
							break;
						}
						j++;
					}
				}
				else{
					int m = 0;
					while(ct->info.mavt[m] != '\0'){
						dsdt[dem].mavt[m] = ct->info.mavt[m];
						m++;
					}
					dsdt[dem].mavt[m] = '\0';

					dsdt[dem].doanhthu = ct->info.soluong * ct->info.dongia*(100 + ct->info.VAT)/100;
					dem++;
					}
					ct = ct->next;
				}
			}	
			hd = hd->next;
		}
		sl++;
	}
	// s?p x?p m?ng
	int left = 0;
	int right = dem-1;
	mergeSort_doanhthu(dsdt, left, right);
	

	// in ra
	for(int j = 0; j < dem && j < 10; j++){
		VAT_TU* p = timVT(root, dsdt[j].mavt);

   		if(p != NULL){
        	cout << p->info.tenvt <<" "<< dsdt[j].doanhthu<< endl;
    	}
	}

	//giai phong 
	delete[] dsdt;
}

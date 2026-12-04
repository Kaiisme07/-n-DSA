// In danh sách nhân viên theo th? t? tên nhân viên tang d?n, 
//n?u trùng tên thì tang d?n theo h? ra màn hình, 1 nhân viên / dòng//

bool sosanhnv(nv *a, nv*b){
    if(a->ten != b->ten){
        return a->ten < b->ten;
    }
    else{
        return a->ho < b->ho;
    }
}

void merge(nv *p[], int left, int mid, int right){
    int i = left;
    int j = mid + 1;
    int k = 0;  nv *temp[500];
        while(i <= mid && j <= right){
            if(sosanhnv(p[i],p[j])){
                temp[k] = p[i];
                i++;
            }
            else{
                temp[k] = p[j];
                j++;
            }
            k++;
        }
         
        while(i <= mid){
            temp[k] = p[i];
            i++;
            k++;
        }

        while(j <= right){
            temp[k] = p[j];
            j++;
            k++;
        }
    int x = 0;
    for(left; left <= right; left++){
        p[left] = temp[x];
        x++;
    }
}

void mergeSort(nv *p[], int left, int right){
    if(left >= right) return;
    int mid = (left + right) / 2;

    mergeSort(p, left, mid);
    mergeSort(p, mid + 1, right);
    merge(p, left, mid, right);
}

void in_dsnv_theoten(DS_NV x){
nv *p[500];
int i = 0;
while(i < x.i){
    p[i] = x.ds[i];
    i++;
}

int left = 0;
int right = x.i - 1;
mergeSort(p, left, right);
for (int j = 0; j <= right; j++){
    cout << p[j]->manv << " " << p[j]->ho << " " << p[j]->ten <<" "<< p[j]->phai << endl;
    }
}

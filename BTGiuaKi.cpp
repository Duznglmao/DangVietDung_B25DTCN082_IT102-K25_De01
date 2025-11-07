#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main() {
    int arr[100];
    int currentIndex = 0;
    int isSorted = 0;  
    int choice, number, i, j;
    int min_value, index_to_delete;
    int indexInsert, valueInsert;
    int max_index, temp;
    int searchValue, found_index;
    int left, right, mid;

    do {
        printf("=============================================================\n");
        printf("                           MENU                              \n");
        printf("=============================================================\n");
        printf("1. Nhap so luong phan tu va gia tri tung phan tu cho mang\n");
        printf("2. In ra cac phan tu trong mang\n");
        printf("3. In cac so nguyen to co trong mang\n");
        printf("4. Tim gia tri nho nhat trong mang\n");
        printf("5. Them moi mot phan tu vao mot vi tri cu the\n");
        printf("6. Xoa phan tu tai mot vi tri cu the\n");
        printf("7. Sap xep mang theo thu tu tang dan (Selection Sort)\n");
        printf("8. Tim kiem phan tu bang Binary Search (mang phai da sap xep)\n");
        printf("9. Sap xep: so le truoc, so chan sau (giu thu tu tuong doi)\n");
        printf("10. Dao nguoc mang\n");
        printf("11. Thoat\n");
        printf("-------------------------------------------------------------\n");
        printf("So phan tu hien tai: %d\n", currentIndex);
        printf("Nhap lua chon (1-11): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                printf("Nhap so phan tu muon them: ");
                scanf("%d", &number);
                if (number < 1 || currentIndex + number > 100) {
                    printf("So luong khong hop le hoac mang day!\n");
                } else {
                    for (i = 0; i < number; i++) {
                        printf("arr[%d] = ", currentIndex);
                        scanf("%d", &arr[currentIndex++]);
                    }
                    printf("Da them %d phan tu. Tong: %d\n", number, currentIndex);
                    isSorted = 0;
                }
                break;
            }
            case 2: {
                if (currentIndex == 0) {
                    printf("Mang rong!\n");
                } else {
                    printf("Cac phan tu trong mang:\n");
                    for (i = 0; i < currentIndex; i++) {
                        printf("arr[%d] = %d\n", i, arr[i]);
                    }
                }
                break;
            }
            case 3: {
                if (currentIndex == 0) {
                    printf("Mang rong!\n");
                    break;
                }
                printf("Cac so nguyen to trong mang: ");
                int hasPrime = 0;
                for (i = 0; i < currentIndex; i++) {
                    int isPrime = 1;
                    if (arr[i] < 2) {
                        isPrime = 0;
                    } else {
                        for (j = 2; j <= (int)sqrt(arr[i]); j++) {
                            if (arr[i] % j == 0) {
                                isPrime = 0;
                                break;
                            }
                        }
                    }
                    if (isPrime) {
                        printf("%d ", arr[i]);
                        hasPrime = 1;
                    }
                }
                if (!hasPrime) {
                	printf("Khong co so nguyen to trong mang\n");
				}
                printf("\n");
                break;
            }
            case 4: {
                if (currentIndex == 0) {
                    printf("Mang rong!\n");
                    break;
                }
                min_value = arr[0];
                for (i = 1; i < currentIndex; i++) {
                    if (arr[i] < min_value) {
                        min_value = arr[i];
                    }
                }
                printf("Gia tri nho nhat cua mang la: %d\n", min_value);
                break;
            }
            case 5: {
                if (currentIndex >= 100) {
                    printf("Mang day! Khong the them\n");
                    break;
                }
                printf("Nhap chi so can chen (0 den %d): ", currentIndex);
                scanf("%d", &indexInsert);
                if (indexInsert < 0 || indexInsert > currentIndex) {
                    printf("Chi so khong hop le!\n");
                } else {
                    printf("Nhap gia tri can chen: ");
                    scanf("%d", &valueInsert);
                    for (i = currentIndex; i > indexInsert; i--) {
                        arr[i] = arr[i - 1];
                    }
                    arr[indexInsert] = valueInsert;
                    currentIndex++;
                    isSorted = 0;
                    printf("Da chen thanh cong!\n");
                }
                break;
            }
            case 6: {
                if (currentIndex == 0) {
                    printf("Mang rong! Khong the xoa\n");
                    break;
                }
                printf("Nhap chi so can xoa (0-%d): ", currentIndex - 1);
                scanf("%d", &index_to_delete);
                if (index_to_delete < 0 || index_to_delete >= currentIndex) {
                    printf("Chi so khong hop le!\n");
                } else {
                    for (i = index_to_delete; i < currentIndex - 1; i++) {
                        arr[i] = arr[i + 1];
                    }
                    currentIndex--;
                    isSorted = 0;
                    printf("Xoa thanh cong!\n");
                }
                break;
            }
            case 7: {
                if (currentIndex <= 1) {
                    printf("Mang qua ngan de sap xep!\n");
                    break;
                }
                for (i = 0; i < currentIndex - 1; i++) {
                    max_index = i;
                    for (j = i + 1; j < currentIndex; j++) {
                        if (arr[j] < arr[max_index]) {
                            max_index = j;
                        }
                    }
                    if (max_index != i) {
                        temp = arr[i];
                        arr[i] = arr[max_index];
                        arr[max_index] = temp;
                    }
                }
                isSorted = 1;
                printf("Mang sau khi sap xep tang dan:\n");
                for (i = 0; i < currentIndex; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                break;
            }
            case 8: {
                if (currentIndex == 0) {
                    printf("Mang rong!\n");
                    break;
                }
                if (!isSorted) {
                    printf("Mang chua duoc sap xep! Vui long chon 7 truoc.\n");
                    break;
                }
                printf("Nhap gia tri can tim: ");
                scanf("%d", &searchValue);
                found_index = -1;
                left = 0;
                right = currentIndex - 1;
                while (left <= right) {
                    mid = left + (right - left) / 2;
                    if (arr[mid] == searchValue) {
                        found_index = mid;
                        break;
                    }
                    if (arr[mid] < searchValue)
                        left = mid + 1;
                    else
                        right = mid - 1;
                }
                if (found_index != -1)
                    printf("Tim thay tai vi tri: %d\n", found_index);
                else
                    printf("Khong tim thay!\n");
                break;
            }
            case 9: {
                printf("Case dang thi cong, vui long thu lai sau...\n");
                break;
            }
            case 10: {
                if (currentIndex == 0) {
                    printf("Mang rong!\n");
                    break;
                }
                for (i = 0; i < currentIndex / 2; i++) {
                    temp = arr[i];
                    arr[i] = arr[currentIndex - 1 - i];
                    arr[currentIndex - 1 - i] = temp;
                }
                printf("Mang sau khi dao nguoc:\n");
                for (i = 0; i < currentIndex; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                isSorted = 0;
                break;
            }
            case 11: {
                printf("Chuong trinh se phat no\n");
                printf("BOOMM\n");
                exit(0);
            }
            default: {
                printf("Lua chon khong hop le! Vui long nhap tu 1-11\n");
                break;
            }
        }
    } while (choice != 11);

    return 0;
}

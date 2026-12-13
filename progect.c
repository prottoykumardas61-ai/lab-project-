
#include <stdio.h>
#include <string.h>

#define MAX 20
#define MAX_BUDGET 10000


typedef struct {
    char name[50];
    int price;
    float rating;
    int value;
} Product;

Product products[] = {
    {"Xiaomi Redmi Buds", 50, 4.5, 45},
    {"Realme Buds Wireless", 60, 4.6, 46},
    {"Samsung Galaxy Buds", 90, 4.8, 48},
    {"Apple AirPods Pro", 220, 4.9, 49},
    {"Sony WH Headphones", 180, 4.7, 47},
    {"JBL Tune Headphones", 120, 4.6, 46},
    {"Boat Rockerz Earbuds", 40, 4.4, 44},
    {"Noise Buds VS104", 45, 4.5, 45}
};

int n = 8;

// Swap function
void swap(Product *a, Product *b) {
    Product temp = *a;
    *a = *b;
    *b = temp;
}

// Display products
void display(Product arr[], int size) {
    printf("\n---------- Products ----------\n");

    for (int i = 0; i < size; i++) {
        printf("%d. %s | Price: $%d | Rating: %.1f\n",
               i + 1, arr[i].name,
               arr[i].price, arr[i].rating);
    }
}

// QUICK SORT (Rating High to Low)

int partition(Product arr[], int low, int high) {
    float pivot = arr[high].rating;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j].rating > pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Product arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// MERGE SORT (Price Low to High)

void mergeLow(Product arr[], int l, int mid, int r) {
    Product temp[MAX];
    int i = l, j = mid + 1, k = l;

    while (i <= mid && j <= r) {
        if (arr[i].price <= arr[j].price)
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= r)
        temp[k++] = arr[j++];

    for (i = l; i <= r; i++)
        arr[i] = temp[i];
}

void mergeSortLow(Product arr[], int l, int r) {
    if (l < r) {
        int mid = (l + r) / 2;

        mergeSortLow(arr, l, mid);
        mergeSortLow(arr, mid + 1, r);

        mergeLow(arr, l, mid, r);
    }
}

// MERGE SORT (Price High to Low)

void mergeHigh(Product arr[], int l, int mid, int r) {
    Product temp[MAX];
    int i = l, j = mid + 1, k = l;

    while (i <= mid && j <= r) {
        if (arr[i].price >= arr[j].price)
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= r)
        temp[k++] = arr[j++];

    for (i = l; i <= r; i++)
        arr[i] = temp[i];
}

void mergeSortHigh(Product arr[], int l, int r) {
    if (l < r) {
        int mid = (l + r) / 2;

        mergeSortHigh(arr, l, mid);
        mergeSortHigh(arr, mid + 1, r);

        mergeHigh(arr, l, mid, r);
    }
}

// 0/1 KNAPSACK

void knapsack(Product items[], int count, int W) {
    int dp[MAX + 1][MAX_BUDGET + 1] = {0};

    if (W > MAX_BUDGET) {
        printf("Budget is too large!\n");
        return;
    }

    for (int i = 1; i <= count; i++) {
        for (int w = 0; w <= W; w++) {

            if (items[i - 1].price <= w) {
                int include = items[i - 1].value +
                    dp[i - 1][w - items[i - 1].price];

                int exclude = dp[i - 1][w];

                dp[i][w] = (include > exclude)
                           ? include : exclude;
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // Find selected products
    int w = W;
    int total = 0;

    printf("\n------ Optimized Cart ------\n");

    for (int i = count; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf("%s - $%d\n",
                   items[i - 1].name,
                   items[i - 1].price);

            total += items[i - 1].price;
            w -= items[i - 1].price;
        }
    }

    printf("\nTotal Shopping Cost: $%d\n", total);
    printf("Remaining Budget: $%d\n", W - total);
    printf("Maximum Shopping Value: %d\n", dp[count][W]);
}


int main() {
    int choice, budget;

    Product arr[MAX];

    while (1) {

        printf("    SMART SHOPPING ASSISTANT\n");


        printf("1. Display Products\n");
        printf("2. Sort by Rating (Quick Sort)\n");
        printf("3. Price Low to High (Merge Sort)\n");
        printf("4. Price High to Low (Merge Sort)\n");
        printf("5. Optimize Shopping Cart (Knapsack)\n");
        printf("0. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for shopping!\n");
            break;
        }

        // Copy original products
        for (int i = 0; i < n; i++)
            arr[i] = products[i];

        switch (choice) {

            case 1:
                display(products, n);
                break;

            case 2:
                quickSort(arr, 0, n - 1);
                display(arr, n);
                break;

            case 3:
                mergeSortLow(arr, 0, n - 1);
                display(arr, n);
                break;

            case 4:
                mergeSortHigh(arr, 0, n - 1);
                display(arr, n);
                break;

            case 5:
                printf("Enter your budget: ");
                scanf("%d", &budget);

                if (budget < 0) {
                    printf("Invalid budget!\n");
                    break;
                }

                knapsack(products, n, budget);
                break;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}


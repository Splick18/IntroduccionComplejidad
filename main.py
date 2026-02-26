import time
import random
import sys
import matplotlib.pyplot as plt

# ---------- ORDENAMIENTO ----------
def bubble_sort(arr):
    n = len(arr)
    for i in range(n-1):
        for j in range(n-i-1):
            if arr[j] > arr[j+1]:
                arr[j], arr[j+1] = arr[j+1], arr[j]

def merge_sort(arr):
    if len(arr) > 1:
        mid = len(arr)//2
        L = arr[:mid]
        R = arr[mid:]
        merge_sort(L)
        merge_sort(R)
        i = j = k = 0
        while i < len(L) and j < len(R):
            if L[i] < R[j]:
                arr[k] = L[i]; i += 1
            else:
                arr[k] = R[j]; j += 1
            k += 1
        while i < len(L):
            arr[k] = L[i]; i += 1; k += 1
        while j < len(R):
            arr[k] = R[j]; j += 1; k += 1

def quick_sort(arr):
    if len(arr) <= 1:
        return arr
    pivot = arr[len(arr)//2]
    left = [x for x in arr if x < pivot]
    middle = [x for x in arr if x == pivot]
    right = [x for x in arr if x > pivot]
    return quick_sort(left) + middle + quick_sort(right)

# ---------- BÚSQUEDA ----------
def linear_search(arr, x):
    for i in range(len(arr)):
        if arr[i] == x:
            return i
    return -1

def binary_search(arr, x):
    l, r = 0, len(arr)-1
    while l <= r:
        m = (l+r)//2
        if arr[m] == x:
            return m
        elif arr[m] < x:
            l = m+1
        else:
            r = m-1
    return -1

# Construcción de tabla hash optimizada
def build_hash_table(arr):
    table_size = len(arr)*2
    hash_table = [-1]*table_size
    for val in arr:
        idx = val % table_size
        while hash_table[idx] != -1:
            idx = (idx+1) % table_size
        hash_table[idx] = val
    return hash_table, table_size

def hash_search(hash_table, table_size, x):
    idx = x % table_size
    while hash_table[idx] != -1:
        if hash_table[idx] == x:
            return idx
        idx = (idx+1) % table_size
    return -1

# ---------- EXPERIMENTOS ----------
sizes = [10, 100, 1000, 10000, 50000]  # límite más razonable para BubbleSort
results = {"BubbleSort":[], "MergeSort":[], "QuickSort":[],
           "LinearSearch":[], "BinarySearch":[], "HashSearch":[]}

repeticiones = 3  # promedio de tiempos

for n in sizes:
    arr = [random.randint(0, n*10) for _ in range(n)]
    print(f"\n===== Arreglo de {n} elementos =====")
    print(f"Memoria usada: {sys.getsizeof(arr)} bytes")

    # Bubble Sort
    tiempos = []
    for _ in range(repeticiones):
        copy1 = arr[:]
        start = time.time()
        bubble_sort(copy1)
        end = time.time()
        tiempos.append(end-start)
    results["BubbleSort"].append(sum(tiempos)/repeticiones)
    print(f"BubbleSort: {results['BubbleSort'][-1]:.5f} seg")

    # Merge Sort
    tiempos = []
    for _ in range(repeticiones):
        copy2 = arr[:]
        start = time.time()
        merge_sort(copy2)
        end = time.time()
        tiempos.append(end-start)
    results["MergeSort"].append(sum(tiempos)/repeticiones)
    print(f"MergeSort: {results['MergeSort'][-1]:.5f} seg")

    # Quick Sort
    tiempos = []
    for _ in range(repeticiones):
        copy3 = arr[:]
        start = time.time()
        copy3 = quick_sort(copy3)
        end = time.time()
        tiempos.append(end-start)
    results["QuickSort"].append(sum(tiempos)/repeticiones)
    print(f"QuickSort: {results['QuickSort'][-1]:.5f} seg")

    # Construcción de tabla hash una sola vez
    hash_table, table_size = build_hash_table(arr)

    # Búsquedas
    target = arr[random.randint(0, n-1)]

    start = time.time()
    linear_search(copy3, target)
    end = time.time()
    results["LinearSearch"].append(end-start)
    print(f"LinearSearch: {end-start:.5f} seg")

    start = time.time()
    binary_search(copy3, target)
    end = time.time()
    results["BinarySearch"].append(end-start)
    print(f"BinarySearch: {end-start:.5f} seg")

    start = time.time()
    hash_search(hash_table, table_size, target)
    end = time.time()
    results["HashSearch"].append(end-start)
    print(f"HashSearch: {end-start:.5f} seg")

# ---------- GRÁFICAS ----------
for algo in results:
    plt.plot(sizes, results[algo], label=algo)

plt.xlabel("Tamaño del arreglo")
plt.ylabel("Tiempo (segundos)")
plt.title("Comparación de algoritmos en Python (optimizado sin psutil)")
plt.yscale("log")  # escala logarítmica para mejor visualización
plt.legend()
plt.show()
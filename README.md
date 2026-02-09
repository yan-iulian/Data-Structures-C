# Portofoliu Structuri de Date în C

Acest depozit conține implementări curate și eficiente ale structurilor de date comune în limbajul C. Fiecare proiect este independent, având propriul său fișier `main.c` și un fișier de intrare `data.txt` ca exemplu.

## Structură

### 1. Liste Înlănțuite (Linked Lists)
- **Listă Simplu Înlănțuită** (`LinkedLists/SinglyLinkedList`) - Implementare de bază a unei liste simplu înlănțuite cu inserare și parcurgere.
- **Listă Dublu Înlănțuită** (`LinkedLists/DoublyLinkedList`) - O listă dublu înlănțuită care permite parcurgerea în ambele direcții.
- **Listă Modulară** (`LinkedLists/ModularList`) - O implementare curată care separă logica listei (`lista.c`, `lista.h`) de modelul de date (`masina.c`) și programul principal.
- **Listă Dublu Înlănțuită Modulară** (`LinkedLists/ModularDoublyList`) - O implementare modulară a unei liste dublu înlănțuite.

### 2. Tabele de Dispersie (Hash Tables)
- **Hash Table cu Înlănțuire** - O implementare de tabelă de dispersie care folosește înlănțuirea (liste înlănțuite) pentru a gestiona coliziunile.

### 3. Arbori (Trees)
- **Arbore AVL** - Un arbore binar de căutare echilibrat automat.
- **Arbore AVL - Zboruri** - Un arbore AVL care gestionează date complexe despre Zboruri (`CursaAeriana`).
- **Arbore Binar de Căutare (BST)** - O implementare standard a unui arbore binar de căutare.
- **Heap** - O implementare de heap binar (logica min-heap/max-heap).
- **Coadă de Prioritate (Priority Queue)** - O coadă de prioritate bazată pe heap care gestionează structuri de tip `Task`.

## Modalitatea de compilare și rulare

Fiecare folder conține un fișier `main.c` și un fișier `data.txt`. Se poate compila oricare  fișier deschizând folderul în Visual Studio și apăsând butonul de rulare.

*Notă*: Aplicațiile se așteaptă ca fișierul `data.txt` să fie în același director cu executabilul.

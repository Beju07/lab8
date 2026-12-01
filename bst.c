#include "DS.h"

/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Оруулахдаа хоёртын хайлтын модны зарчмаар оруулах бөгөөд оруулсан
  байрлалаас дээшхи өвөг эцгийн `len`, `height` утгууд өөрчлөгдөнө.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
 */
int getlen(Elm *p) {
        if(p==NULL)
                return 0;
        return p->len;
}
int getheight(Elm *p) {
        if(p==NULL)
                return 0;
        return p->height;
}
int max(int a,int b){
        if (a>b)
                return a;
        return b;
}
void update(Elm *p){
        if (p==NULL)
                return;
        p->len=1+getlen(p->L)+getlen(p->R);
        p->height=1+max(getheight(p->L),getheight(p->R));
}
Elm *insert(Elm *p, int x)
{
        if (p == NULL) {
        Elm *newNode = malloc(sizeof(Elm));

        if (newNode == NULL)
            return NULL;

        newNode->x = x;
        newNode->len = 1;
        newNode->height = 1;
        newNode->L = NULL;
        newNode->R = NULL;

        return newNode;
    }

        if (x < p->x)
              p->L = insert(p->L, x);
    else if (x > p->x)
        p->R = insert(p->R, x);

    update(p);

    return p;
}

void bs_put(BST *ptree, int x)
{
        ptree->root = insert(ptree->root, x);
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.sssssssssssssssdww
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *bs_get(const BST *ptree, int x)
{
         Elm *p = ptree->root;
        while (p != NULL) {
        if (x == p->x)
            return p;

        if (x < p->x)
            p = p->L;
        else
            p = p->R;
    }

    return NULL;
}

/*
  Устгах функц: ХХМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
 */
Elm *deleteNode(Elm *p, int x)
{
    if (p == NULL)
        return NULL;

    if (x < p->x) {
        p->L = deleteNode(p->L, x);
    }
    else if (x > p->x) {
        p->R = deleteNode(p->R, x);
    }
    else {
        // Case 1 and Case 2
        if (p->L == NULL) {
            Elm *temp = p->R;
            free(p);
            return temp;
        }

        if (p->R == NULL) {
            Elm *temp = p->L;
            free(p);
            return temp;
        }

        // Case 3: Two children
        Elm *temp = p->R;

        while (temp->L != NULL)
            temp = temp->L;

        p->x = temp->x;
        p->R = deleteNode(p->R, temp->x);
    }

    update(p);

    return p;
}

void bs_del(BST *ptree, int x)
{
    ptree->root = deleteNode(ptree->root, x);
}

/*
  Хамгийн багыг устгах функц: ХХМноос хамгийг бага утгыг нь устгах функц.
  Устгасан утгыг буцаана.
 */
int bs_delMin(BST *ptree)
{
    Elm *p = ptree->root;

    while (p->L != NULL)
        p = p->L;

    int x = p->x;

    bs_del(ptree, x);

    return x;
}
/*
  ХХМыг inorder дарааллаар, нэг мөрөнд нэг утга хэвлэнэ.
 */
void inorder(Elm *p)
{
    if (p == NULL)
        return;

    inorder(p->L);

    printf("%d %d %d\n",
           p->x, p->len, p->height);

    inorder(p->R);
}

void bs_inorder(const BST *ptree)
{
    inorder(ptree->root);
}
/*
  ХХМноос `x` утгаас эрс бага буюу тэнцүү байх хэдэн орой байгааг олж буцаана.
  Өөрөөр хэлбэл хоёртын хайлтын модны утгуудыг өсөх дарааллаар байрлуулбал
  `x`-ийг оролцуулаад өмнө хэдэн тоо байх вэ? гэсэн үг.
  `x` утга заавал модонд байх албагүй.
 */

int bs_rank(const BST *ptree, int x)
{
    Elm *p = ptree->root;
    int rank = 0;

    while (p != NULL) {
        if (x < p->x) {
            p = p->L;
        }
        else {
            rank += getlen(p->L) + 1;

            if (x == p->x)
                return rank;

            p = p->R;
        }
    }

    return rank;
}
/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модонд хэдэн орой байгааг олж буцаана.
  Олдохгүй бол -1-ийг буцаана.
 */
int bs_size(const BST *ptree, int x)
{
    Elm *p = bs_get(ptree, x);

    if (p == NULL)
        return -1;

    return p->len;
}

/*
  XXMноос `x`-ээс бага буюу тэнцүү байх хамгийн их утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_floor(const BST *ptree, int x)
{
        // Функцийг хэрэгжүүлнэ үү
}

/*
  XXMноос `x`-ээс их буюу тэнцүү байх хамгийн бага утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_ceiling(const BST *ptree, int x)
{
        // Функцийг хэрэгжүүлнэ үү
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модны өндөр хэд байгааг олж буцаана. Олдохгүй бол -1-ийг буцаана.
 */
int bs_height(const BST *ptree, int x)
{
    Elm *p = bs_get(ptree, x);

    if (p == NULL)
        return -1;

    return p->height;
}


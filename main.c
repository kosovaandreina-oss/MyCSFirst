#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define userMAX 12
#define passMAX 15
char username[userMAX]; //konstantet per madhesine max te username dhe password
char password[passMAX];
//Struktura per administratoret, mesuesit,nxenesit..etj
struct administratoret
{
    char username[userMAX];
    char password[passMAX];
}admin;

struct mesuesit
{
    char username[userMAX];
    char password[passMAX];
}mesues;

struct nxenesit
{
    char username[userMAX];
    char password[passMAX];
}nxenes;

struct lendet
{
    int kodi; //kodi unik i lendes
    char titulli[25];
    char pershkrimi[25];
} lenda;

struct kurset
    {
    int kodi; //kodi unik i kursit
    char titulli[25];
    char pershkrimi[25];
    int lend[5]; //Max 5 lende per kurs

}kurs;

struct progreset
{
    int kursi;
    char nxenesi[userMAX];
    int progresi; //progresi ne perqindje (0-100)
}progres;

//AKSESET E PERDORUESVE
void opsioneAdmini();
void opsioneMesues();
void opsioneNxenes();

//KERKIM/KONTROLL
int search_Admin(char [userMAX]);
int search_Mesues(char [userMAX]);
int search_Nxenes(char [userMAX]);
int search_Kod(int);
int search_KodKurs(int);
int search_Lend(int);
int gjejKursiProgres(int);
int gjejNxenesNeKurs(char [userMAX]);

//void menuProgresi();
void progresKursiID();
void progresNxenesi();
//REGJISTRIME/KRIJIME
void regjistrimAdmin();
void regjistrimMesues();
void regjistrimNxenes();
void shtoLend();
void shtoKurs();
//LOGIMET E PERDORUESVE
int logInAdmin(char [userMAX]);
int logInMesues(char [userMAX]);
int logInNxenes(char [userMAX]);
//MODIFIKIMET
void modifikoMesues();
void modifikoNxenes();
void modifikoLend();
void modifikoKurs();
//FSHIRJET
void fshijMesues();
void fshijNxenes();
void fshijLend();
void fshijKurs();
//MENU NXENES
void regjistrimNxenesNeKurs();
void ndiqLeksion();
//MENU PROGRESI
void shfaqProgres();
void shfaqLendet();
void shfaqKurset();
//Funksioni kryesor i faqes
void faqjaKryesore(){
    int alternativ; //shfaqet menuja kryesore
    printf("\nZgjidhni opsionin: \n1.Login\n2.Regjistohu \n3.Menaxho Kurset \n4.Progresi i kurseve \n5.Log out\n");
    scanf("%d",&alternativ);

    switch (alternativ)
    {
    case 1:
    {          //LOGIMI
        int alternativ;
        printf("Po logoheni si:\n1.Admin\n2.Mesues\n3.Nxenes\n4.Kthehu\n");
        scanf("%d",&alternativ);
        if(alternativ>0 && alternativ<4 ){
        printf("\nVendos Username:\n");
            scanf("%s",username);
        }
            switch (alternativ)
            {
            case 1:
                if(logInAdmin(username)){
                    opsioneAdmini();
                }
                break;
            case 2:
               if(logInMesues(username)){
                    opsioneMesues();
               }
                break;
            case 3:
                if(logInNxenes(username)){
                    opsioneNxenes();
                }
                break;
            case 4 :
                return;
            break;

            default:
            printf("Keni zgjedhur nje opsion te pavlefshem!\n");

                break;
            }

    }


        break;

    case 2://REGJISTRIMI
    {
        int profili;
        printf("\nZgjidhni se si do regjistroheni:\n1.Administrator \n2.Mesues \n3.Nxenes\n4.Kthehu ne menune kryesore.\n");
        scanf("%d",&profili);
        switch (profili)
        {
        case 1:{
            regjistrimAdmin();
            break;
        }
        case 2:{
            regjistrimMesues();
            break;
        }
        case 3:{
            regjistrimNxenes();
            break;
        }
        case 4:
            faqjaKryesore();
            break;

        default:
        printf("\n Ju keni zgjedhur nje opsion te pavlefshem!\n");
            return;
            break;
        }
    }

        break;
    case 3: //MENAXHIMI I KURSEVE-i lejuar vetem per admin ose mesues
{
        int alternativ;
        int booli=0;
        printf("Per te patur akses ne menaxhimin e kurseve duhet te jeni Administrator ose Mesues!\nZgjidhni: 1.Admin 2.Mesues\n");
        scanf("%d",&alternativ);

        if(alternativ>0 && alternativ<3 ){
        printf("Shkruani Username:\n");
        scanf("%s",username);
        }
        //verifikimi i logimit per administrator ose mesues
        switch (alternativ)
        {
        case  1:
        if(logInAdmin(username)==1)
        booli=1;
            break;
        case 2:
        if(logInMesues(username)==1)
        booli=1;
            break;
        default:
        printf("Opsioni i zgjedhur eshte i pavlefshem!\n\n");
        return;
            break;
        }
       // Nese logimi eshte i suksesshem ,shfaqet menuja per menaxhim te kurseve
        if(booli==1){
            while(1){
            printf("MENAXHIM KURSESH\nZgjidhni opsionin:\n\n1.Krijo kurs\n2.Modifiko kurs\n3.Fshij kurs\n4.Kthehu ne menun kryesore\n");
            scanf("%d",&alternativ);

            switch (alternativ)
            {
            case 1 :

                shtoKurs();

                break;
            case 2 :

                modifikoKurs();

                break;
            case 3:

                fshijKurs();

                break;
            case 4:
            return;
                break;

            default:
            printf("Ju nuk keni zgjedhur nje opsion te vlefshem!");
            continue;
                break;
            }
        }

        }

    }
        break;
    case 4: //menuja e progresit
{

        while (1)
        {
            int alternativ;
            printf("Zgjidhni opsionin:\n\n1.Shfaq te gjithe kurset\n2.Shfaq progresin e nje kursi ID\n3.Shfaq progresin ne  nje nxenesi\n4.Kthehu ne menune kryesore\n");
            scanf("%d",&alternativ);
            switch (alternativ)
            {
            case  1:
                shfaqKurset();
                break;
            case 2:
                progresKursiID();
                break;
            case 3:
                progresNxenesi();
                break;
            case 4:
                return;
                break;
            default:
            printf("Keni zgjedhur nje opsion te pavlefshem!\n\n");
            continue;
                break;
            }
        }
    }

        break;
    case 5: //dalja nga programi
    exit(0);
        break;

    default:
    printf("Ju nuk keni zgjedhur nje opsion te vlefshem!");
    faqjaKryesore();
        break;
    }
}

void opsioneAdmini(){

    int alternativ;
    //menuja me opsione per menaxhimin e perdoruesve dhe kurseve
    printf("**Menuja e administratorit**\n\n\n1.Shto Mesues\n2.Modifiko Mesues\n3.Fshij Mesues\n4.Shto Nxenes\n5.Modifiko Nxenes\n6.Fshij Nxenes\n7.Krijo Lende\n8.Modifiko Lende\n9.Fshij lende\n10.Krijo Kurs\n11.Modifiko Kurs\12.Fshij kurs\n13.Kthehu pas\n");
    scanf("%d",&alternativ);
    switch (alternativ)
    {
    case 1:
    regjistrimMesues();
        break;
    case 2:
        modifikoMesues();
        break;
    case 3:
        fshijMesues();
        break;
    case 4:
    regjistrimNxenes();
        break;
    case 5:
        modifikoNxenes();
        break;
    case 6:
        fshijNxenes();
        break;
    case 7:
        shtoLend();
        break;

    case 8:
        modifikoLend();
        break;
    case 9:
        fshijLend();
        break;
    case 10 :
        shtoKurs();
        break;
    case 11:
        modifikoKurs();
        break;
    case 12:
        fshijKurs();
        break;

    case 13:
       return;
        break;
    default:
            printf("\n Ju keni zgjedhur nje opsion te pavlefshem!\n");
        return;
        break;
    }
}

void opsioneMesues(){
    while(1){
    int alternativ; //opsionet qe mesuesi mund te perdore per lende dhe kurse
    printf(" \n**Menuja e mesuesit**\n\n1.Krijo Lende\n2.Modifiko Lende\n3.Fshij lende\n4.Krijo Kurs\n5.Modifiko Kurs\n6.Fshij kurs\n7.Kthehu pas\n");
    scanf("%d",&alternativ);
    switch (alternativ)
    {
    case 1:
        shtoLend();
        break;
    case 2:
        modifikoLend();
        break;
    case 3:
        fshijLend();
        break;
    case 4 :
        shtoKurs();
        break;
    case 5:
        modifikoKurs();
        break;
    case 6:
        fshijKurs();
        break;

    case 7:
       return;
        break;

    default:
            printf("\n Ju keni zgjedhur nje opsion te pavlefshem!\n\n");
            continue;
        break;
    }
}
}

void opsioneNxenes(){
    int alternativ;
    while (1)
    {

    printf("\n\n**Menuja e nxenesit**\n1.Regjistrohu ne kurs\n2.Ndiq leksion\n3.Kthehu\n");
    scanf("%d",&alternativ);
    switch ((alternativ))
    {
    case 1 :
        regjistrimNxenesNeKurs();
        break;
    case 2 :
        ndiqLeksion();
        break;
    case 3 :
        return;
    break;

    default:
    printf("Keni zgjedhur nje opsion te pavlefshem, provoni perseri!\n\n");
    continue;
        break;
    }
    }

}
int main()
{
    while(1){
    faqjaKryesore();
    }
    return 0;
}

void shtoLend(){
    int kodi;
    //Merr kodin unik te lendes nga perdoruesi
    printf("\nVendos kodin unik te lendes:\n");
    scanf("%d",&kodi);
    // Kontrollo nese ekziston lenda me te njejtin kod
    if(search_Kod(kodi)==1){
        printf("\nKodi unik i perket nje lende tjeter\n");
        faqjaKryesore();
    }
    else{
        lenda.kodi=kodi;
    getchar();
    //marrja e te dhenave te reja
    printf("\nVendos titullin e lendes:\n");
    fgets(lenda.titulli,sizeof(lenda.titulli),stdin);

    printf("\nVendos pershkrimin e lendes:\n");
    fgets(lenda.pershkrimi,sizeof(lenda.pershkrimi),stdin);
        // Ruajtja ne skedar
        FILE *flend = fopen("lendet.dat","ab");
        fwrite(&lenda,sizeof(lenda),1,flend);
        fclose(flend);
        printf("\nLenda u shtua me sukses!\n");
        faqjaKryesore();
            }
}
int search_Kod(int a){
    FILE *flend = fopen("lendet.dat","rb");
    while(fread(&lenda,sizeof(lenda),1,flend)){
        if(lenda.kodi==a){
            fclose(flend);
            return 1; //ekziston
        }
    }
    fclose(flend);
    return 0; //nuk ekziston
}
int search_KodKurs(int a){
    FILE *fkurs = fopen("kurset.dat","rb");
    while(fread(&kurs,sizeof(kurs),1,fkurs)){
        if(kurs.kodi==a){
            fclose(fkurs);
            return 1;
        }
    }
    fclose(fkurs);
    return 0;
}
int search_Mesues(char user[userMAX]){
    FILE *fmesues = fopen("mesues.dat","rb");
    while (fread(&mesues,sizeof(mesues),1,fmesues))
    {
        if((strcmp(mesues.username,user))==0){
            fclose(fmesues);
            return  1;
        }
        }

    fclose(fmesues);
    return 0;
}
void modifikoLend(){
    printf("\nShkruani kodin e lendes qe doni te modifikon:\n");
    int kodi;
    scanf("%d",&kodi);
    if(search_Kod(kodi)==0){
        printf("\nLenda nuk u gjet!\n");
        faqjaKryesore();
    }
    else{
        int booli=0;
        FILE *flend = fopen("lendet.dat","rb");
        FILE *ft = fopen("temp.dat","ab");

        while(fread(&lenda,sizeof(lenda),1,flend)){
        if(kodi==lenda.kodi){
printf("%d",lenda.kodi);
        int kodi;
        char titulli[25],pershkrimi[25];
        printf("\nVendos kodin e ri unik te lendes:\n");
        scanf("%d",&kodi);
        getchar();

        printf("\nVendos titullin e ri te lendes:\n");
        fgets(titulli,sizeof(titulli),stdin);

        printf("\nVendos pershkrimin e ri te lendes:\n");
        fgets(pershkrimi,sizeof(pershkrimi),stdin);

        if(search_Kod(kodi)==1)
        booli=1;

        lenda.kodi=kodi;
        strcpy(lenda.titulli,titulli);
        strcpy(lenda.pershkrimi,pershkrimi);
        }
        fwrite(&lenda,sizeof(lenda),1,ft);
    }
    fclose(flend);
    fclose(ft);
    if(booli==1){
        printf("\nKodi unik i perket nje lende tjeter,te dhenat nuk u ruajten!\n");
    }
    else{
        printf("test");
        remove("lendet.dat");
        rename("temp.dat","lendet.dat");
    }
    }
}

void fshijLend(){
    printf("\nShkruani kodin e lendes qe doni te fshini:\n");
    int kodi;
    scanf("%d",&kodi);
    if(search_Kod(kodi)==0){
        printf("\nLenda nuk u gjet!\n");
        faqjaKryesore();
    }
    else{
        int booli=0;
        FILE *flend = fopen("lendet.dat","rb");
        FILE *ft = fopen("temp.dat","ab");

        while(fread(&lenda,sizeof(lenda),1,flend)){
        if(kodi==lenda.kodi)
        continue; //mos shkruaj kete lende
        fwrite(&lenda,sizeof(lenda),1,ft);
    }
    fclose(flend);
    fclose(ft);

        printf("\nLenda u fshi nga lista e lendeve!\n");
        remove("lendet.dat");
        rename("temp.dat","lendet.dat");
    }
} //Shfaq te gjitha lendet e ruajtura ne skedarin "lendet.dat"
void shfaqLendet(){
    FILE *flend = fopen("lendet.dat","rb");//hap skedarin per lexim binar
    while((fread(&lenda,sizeof(lenda),1,flend))){
        printf("\n%s",lenda.titulli);
        printf(" %d",lenda.kodi);
        printf("\n%s",lenda.pershkrimi);
    }
    fclose(flend);//mbyll skedarin
    printf("\nu krye leximi");
}

int search_Lend(int kodi){ //kerkon nje lende sipas kodit
    FILE *flend = fopen("lendet.dat","rb");
    while (fread(&lenda,sizeof(lenda),1,flend)) //kontrollo cdo lende
    {
        if(kodi==lenda.kodi){ //Nese gjeti lenden me kodin e kerkuar
            fclose(flend);//Mbyll skedarin
            return 1;//Kthe 1 ,sukses
        }
    }
    fclose(flend);
    return 0;

}
//Shto nje kurs te ri
void shtoKurs(){
    int kodi;
    printf("\nVendos kodin unik te kursit:\n");
    scanf("%d",&kodi);//Merr kodin e kursit nga perdoruesi
    if(search_KodKurs(kodi)==1){ //Kontrollo nese kursi ekziston tashme
        printf("\nKodi unik i perket nje kursi tjeter\n");
        return;
    }
    else{
        kurs.kodi=kodi;//Vendos kodin e ri
    getchar();//Pastro buffer-in e inputit
    printf("\nVendos titullin e Kursit:\n");
    fgets(kurs.titulli,sizeof(kurs.titulli),stdin);

    printf("\nVendos pershkrimin e kursit:\n");
    fgets(kurs.pershkrimi,sizeof(kurs.pershkrimi),stdin);

    int kodiLendes,i=0,j=0,shtim, v[5] ;
//Shto lendet ne kurs
    do{
        if(i==5){ //Max 5 lende
            printf("Nuk mund te shtohen me lend ne kurs!\n");
            break;
        }
        printf("\nShkruani kodin e lendes qe doni te shtoni ne kurs:\n");
        scanf("%d",&kodiLendes);
        for(j=0;j<i;j++){ //kontrollo nese lenda eshte shtuar tashme
            if(kodiLendes==v[j]){
                printf("Kjo lende eshte shtuar ne kete kurs!\n");
                continue;
            }
        } //Kontrollo nese lenda ekziston
        if(search_Lend(kodiLendes)==1){

        kurs.lend[i]=kodiLendes; //Shto lenden ne kurs
        v[i]=kodiLendes; //Ruaj ne varg per kontroll

        i++;
    }
    else{
     printf("Lenda me kete kode nuk ekziston!\n");
    }
    printf("Deshironi  te shtoni lend tjeter?\n1.Po\n0.Jo\n");
        scanf("%d",&shtim);
    } while (shtim==1);
        FILE *fkurs = fopen("kurset.dat","ab");//Ruaj kursin ne skedare
        fwrite(&kurs,sizeof(kurs),1,fkurs);
        fclose(fkurs);
        printf("\nKursi u krijua me sukses!\n");
}
        return;
}
//Modifikon nje kurs ekzistues
void modifikoKurs(){
    int kodi;
    printf("Shkruani Id e kursit qe doni te modifikoni:\n");
    scanf("%d",&kodi);
    if(search_KodKurs(kodi)==0){ //Kontrollo nese kursi ekziston
        printf("Kodiunik i kursit nuk eshte i sakt!\n");
        return;
    }
    else{
        //Hap skedaret per modifikim
        FILE *fkurs = fopen("kurset.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        int ndryshimi;
        while(fread(&kurs,sizeof(kurs),1,fkurs)){

        if(kodi==kurs.kodi){
        printf("Zgjidhni se cfare doni te ndryshoni:\n1.Titullin e kursit\n2.Kodin e kursit\n3.Pershkrimin\n4.Lendet");
        scanf("%d",&ndryshimi);
        getchar();

        switch (ndryshimi){
        case 1:
            printf("Shkruani titullin e ri te lendes:");
            fgets(kurs.titulli,sizeof(kurs.titulli),stdin);
            break;
        case 2:
            printf("Vendos Kodin e ri te kursit:\n");
            scanf("%d",&kurs.kodi);
            getchar();
            break;
        case 3:
            printf("Shkruani pershkrimin e ri te kursit:\n");
            fgets(kurs.pershkrimi,sizeof(kurs.pershkrimi),stdin);
            break;
        case 4:{
        int kodiLendes, i=0 , shtim ;
        do{
            if(i==5){
                printf("Nuk mund te shtohen me lend ne kurs!\n");
                break;
            }
            printf("\nShkruani kodin e lendeve te reja qe doni te shtoni ne kurs:\n");
            scanf("%d",&kodiLendes);

            kurs.lend[i]=kodiLendes;
            printf("Deshironi  te shtoni lend tjeter?\n1.Po\n0.Jo\n");
            scanf("%d",&shtim);
            if(shtim==0){}
            break;

            i++;
        } while (search_Kod(kodiLendes)==1);
        }

            break;

        default:

        printf("Nuk keni zgjedhur nje opsion te vlefshem!\n");
            break;
        }
        }
        fwrite(&kurs,sizeof(kurs),1,ft); //Shkruaj kursin ne skedarin e perkohshem
        }
        fclose(fkurs);
        fclose(ft);
    //Zevendeso skedarin e vjeter me te rinj
        remove("kurset.dat");
        rename("temp.dat", "kurset.dat");
    }
return;
}
void fshijKurs(){ //Fshin nje kurs nga sistemi
    int kodi;
    printf("Shkruani Id e kursit qe doni te fshini:\n");
    scanf("%d",&kodi);
    if(search_KodKurs(kodi)==0){
        printf("Kodi unik i kursit nuk eshte i sakt!\n");
        return;
    }
    else{

        FILE *fkurs = fopen("kurset.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        int ndryshimi;
        while(fread(&kurs,sizeof(kurs),1,fkurs)){ //Kopjo te gjitha kurset pervec atij qe do te fshihet

        if(kodi==kurs.kodi){
       continue;//Anashkalo kursin qe do te fshihet
        }

        fwrite(&kurs,sizeof(kurs),1,ft);
        }
        fclose(fkurs);
        fclose(ft);
    }

        remove("kurset.dat");
        rename("temp.dat", "kurset.dat");
return;
}
//Kerkon nje administrator sipas emrit te perdoruesit
int search_Admin(char a[userMAX]){

    FILE *fa = fopen("admin.dat","rb");
    while(fread(&admin,sizeof(admin),1,fa)){
        if((strcmp(admin.username,a))==0){ //Krahaso emrat e perdoruesve
            fclose(fa);
            return 1;
        }
    }
    fclose(fa);
    return 0;

}
//Regjistron nje admin te ri
void regjistrimAdmin(){

    char username[userMAX];
    printf("\nVendos Username e adminit:\n");
    scanf("%s",username);
    if((search_Admin(username))==1){ //Kontrollo nese ekziston tashme
        printf("\nKy username i perket nje admini tjeter!\n");
        return;
    }
    else{
        strcpy(admin.username,username);
    printf("\nVendos password:\n");
    scanf("%s",admin.password);

    FILE *fa = fopen("admin.dat","ab");
    fwrite(&admin,sizeof(admin),1,fa);
    fclose(fa);

    printf("\nAdministratori u regjistrua me sukses!\n");
    return;   //faqjaKryesore();
    }
}
//Regjistron nje mesues te ri
void regjistrimMesues(){

    char username[userMAX];
    printf("\nVendos Username e mesuesit:\n");
    scanf("%s",username);
    if((search_Mesues(username))==1){
        printf("\nKy username i perket nje mesuesi tjeter!\n");
        return;
    }
    else{
        strcpy(mesues.username,username);
    printf("\nVendos password:\n");
    scanf("%s",mesues.password);
//Ruaj mesuesin e ri ne skedar
    FILE *fmesues = fopen("mesues.dat","ab");
    fwrite(&mesues,sizeof(mesues),1,fmesues);
    fclose(fmesues);

    printf("\nMesuesi u regjistrua me sukses!\n");
    return;   // menaxhoPerdorues();
    }
}
//Modifikon te dhenat e nje mesuesi
void modifikoMesues(){
    char username[userMAX],password[passMAX];
    printf("Shkruani username e mesuesit qe doni te modifikoni:\n");
    scanf("%s",username);
    if((search_Mesues(username))==0){
        printf("\nMesuesi nuk eshte i rejistruar.\n");
       return;
    }
    else{ //hap skedaret per modifikim
        FILE *fmesues = fopen("mesues.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        while (fread(&mesues,sizeof(mesues),1,fmesues)) //lexo cdo mesues
        {
            if(strcmp(username,mesues.username)==0){ //gjej mesuesin per tu modifikuar
                printf("\nShkruani usernamein e ri te mesuesit:\n");
                scanf("%s",username);
                if((search_Mesues(username)==1)){ //Kontrollo nese ky username eshte i lire
                    printf("\nKy username i perket nje mesuesi tjeter!\n");
                    return;
                    break;
                }

                printf("\nShkruani passwordin e ri te mesuesit:\n");
                scanf("%s",password);
                strcpy(mesues.username,username); //perditeso emrin,fjalekalimin
                strcpy(mesues.password,password);
            }
            fwrite(&mesues,sizeof(mesues),1,ft);//shkruaj nje emer te perkohshem
        }
        fclose(ft);
        fclose(fmesues);
        remove("mesues.dat");
        rename("temp.dat","mesues.dat");
        printf("\nModifikimi u realizua me sukses!\n");
        return;
    }
}
//Fshin nje mesues nga sistemi
void fshijMesues(){
    char username[userMAX],password[passMAX];
    printf("Shkruani username e mesuesit qe doni te fshini:\n");
    scanf("%s",username);
    if((search_Mesues(username))==0){
        printf("\nMesuesi nuk eshte i regjistruar ne list.\n");
        return;
    }
    else{
        FILE *fmesues = fopen("mesues.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        while (fread(&mesues,sizeof(mesues),1,fmesues))
        {
            if(strcmp(username,mesues.username)==0){
                continue;
            }
            fwrite(&mesues,sizeof(mesues),1,ft);
        }
        fclose(ft);
        fclose(fmesues);
        remove("mesues.dat");
        rename("temp.dat","mesues.dat");
        return;
    }
}
//Shfaq te gjitha kurset e regjistruara
void shfaqKurset(){
    FILE *fkurs = fopen("kurset.dat","rb");
    if(fkurs == NULL){
        printf("Nuk ka asnje kurs te regjistruar!\n");
    }
    while(fread(&kurs,sizeof(kurs),1,fkurs)){
        printf("\nTitulli: %s\n",kurs.titulli);
        printf("Kodi i kursit: %d\n",kurs.kodi);
        printf("Pershkrimi: %s\n",kurs.pershkrimi);
        printf("lendet me kurs:");
        int i;
        for(i=0;i<5;i++){
            if(kurs.lend[i]==0)
            continue;
            printf("%d ",kurs.lend[i]);
        }
        printf("\n");
    }

    fclose(fkurs);
    return;
}
//Kerkon nje nxenes sipas emrit te perdoruesit
int search_Nxenes(char a[userMAX]){ //kontrollon nese ekziston nje nxenes

    FILE *fnxenes = fopen("nxenes.dat","rb");
    while(fread(&nxenes,sizeof(nxenes),1,fnxenes)){
        if((strcmp(nxenes.username,a))==0){
            fclose(fnxenes);
            return 1;
        }
    }
    fclose(fnxenes);
    return 0;

}
//Regjistron nje nxenes te ri ne sistem
void regjistrimNxenes(){

    char username[userMAX];
    printf("\nVendos Username:\n");
    scanf("%s",username);
    if((search_Nxenes(username))==1){
        printf("\nKy username i perket nje nxenesi tjeter!\n");
        return;
    }
    else{
        strcpy(nxenes.username,username);
    printf("\nVendos password:\n");
    scanf("%s",nxenes.password);

    FILE *fnxenes = fopen("nxenes.dat","ab");
    fwrite(&nxenes,sizeof(nxenes),1,fnxenes);
    fclose(fnxenes);

    printf("\nNxenesi u regjistrua me sukses!\n");
    return;   // menaxhoPerdorues();
    }
}
//Fshin nje nxenes
void fshijNxenes(){
    char username[userMAX],password[passMAX];
    printf("Shkruani username e nxenesit qe doni te fshini:\n");
    scanf("%s",username);
    if((search_Nxenes(username))==0){
        printf("\nNxenesi nuk eshte i regjistruar ne list.\n");
        return;
    }
    else{
        FILE *fnxenes = fopen("nxenes.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        while (fread(&nxenes,sizeof(nxenes),1,fnxenes))
        {
            if(strcmp(username,nxenes.username)==0){
                continue;
            }
            fwrite(&nxenes,sizeof(nxenes),1,ft);
        }
        fclose(ft);
        fclose(fnxenes);
        remove("nxenes.dat");
         rename("temp.dat","nxenes.dat");
         printf("\nNxenesi u hoq me sukses nga lista!\n");
    }
    return;
}
//Modifikon te dhenat e nje nxenesi ekzistues
void modifikoNxenes(){
    char username[userMAX],password[passMAX];
    printf("Shkruani username e nxenesit qe doni te modifikoni:\n");
    scanf("%s",username);
    if((search_Nxenes(username))==0){
        printf("\nNxenesi nuk eshte i rejistruar.\n");
        return;
    }
    else{
        FILE *fnxenes = fopen("nxenes.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
        while (fread(&nxenes,sizeof(nxenes),1,fnxenes))
        {
            if(strcmp(username,nxenes.username)==0){
                printf("\nShkruani usernamein e ri te nxenesit:\n");
                scanf("%s",username);
                if((search_Nxenes(username)==1)){
                    printf("\nKy username i perket nje nxenesi tjeter!\n");
                    return;
                    break;
                }

                printf("\nShkruani passwordin e ri te nxenesit:\n");
                scanf("%s",password);
                strcpy(nxenes.username,username);
                strcpy(nxenes.password,password);
            }
            fwrite(&nxenes,sizeof(nxenes),1,ft);
        }
        fclose(ft);
        fclose(fnxenes);
        remove("nxenes.dat");
        rename("temp.dat","nxenes.dat");
        printf("\nModifikimi u realizua me sukses!\n");
        return;
    }
}
//Kerkon nese ekziston progres per nje kurs te caktuar
int search_KursProgres(int a){

    FILE *fpro = fopen("progres.dat","rb");
    while (fread(&progres,sizeof(progres),1,fpro))
    {
        if(a==progres.kursi){
            fclose(fpro);
            return 1;
        }
    }
    return 0;

}

void regjistrimNxenesNeKurs(){

    char username[userMAX];
    int kodi;
    printf("Shkruani Username e nxenesit:\n");
    scanf("%s",username);
    if((search_Nxenes(username))==0){
        printf("Nxenesi nuk ekziston!\n");
        return;
    }
    else{
        printf("Shkruani kodin e kursit ku doni te regjistrimheni:\n");
        scanf("%d",&kodi);
        if((search_KodKurs(kodi))==0){
            printf("Kursi  nuk gjendet!\n");
            return;
        }
        else{

            strcpy(progres.nxenesi,username);
            progres.kursi=kodi;
            progres.progresi=0;

            FILE *fpro = fopen("progres.dat","ab");
            fwrite(&progres,sizeof(progres),1,fpro);

            fclose(fpro);
            return;
        }
    }
}
//Shfaq te gjithe progresin e regjistruar
void shfaqProgres(){

    FILE *fpro = fopen("progres.dat","rb");
    while (fread(&progres,sizeof(progres),1,fpro))
    {
        printf("Kursi: %d \t Nxenesi:%s \t Progresi: %d'%'\n",progres.kursi,progres.nxenesi, progres.progresi );
    }
    fclose(fpro);
}
//Perditeson progresin e nje nxenesi ne nje kurs pas ndjekjes se nje leksioni
void ndiqLeksion(){

    char username[userMAX];
    int kodi;
    printf("Shkruani username e nxenesit:\n");
    scanf("%s",username);
    printf("Shkruani kursin ku doni te ndiqni leksion:\n");
    scanf("%d",&kodi);
    if((gjejKursiProgres(kodi))==1 && (gjejNxenesNeKurs(username)==1)){ //Kontrollon nese nx eshte i regjistruar

        FILE *fpro = fopen("progres.dat","rb");
        FILE *ft = fopen("temp.dat","ab");
       //Perditeso progresin
        while (fread(&progres,sizeof(progres),1,fpro))
        {
            if (progres.kursi==kodi && (strcmp(progres.nxenesi,username)==0))
            {
                progres.progresi+=25;
            }
            if(progres.progresi>100){
                progres.progresi=100;
            }
        }

        fwrite(&progres,sizeof(progres),1,ft);
        fclose(fpro);
        fclose(ft);
        remove("progres.dat");
        rename("temp.dat","progres.dat");
        printf("Ju sapo perfunduat nje leksion!\n");
        return;
    }
    else{
        printf("Nxenesi dhe kursi nuk perkojne me njeri-tjetrin!\n");
        return;
    }
}
void progresKursiID(){ //shfaq progresin e te gjithe nxenesve ne nje kurs te caktuar
    int kodi;
    printf("Shkruani kodin e kursit qe doni te kontrolloni:\n");
    scanf("%d",&kodi);
    if(gjejKursiProgres(kodi)==0){
        printf("Kursi nuk ekziston!\n");
        return;
    }
    else{
        FILE *fpro = fopen("progres.dat","rb");
        printf("Kursi: %d\nNxenesit: ",kodi);
        while (fread(&progres,sizeof(progres),1,fpro))
        {
            if(progres.kursi==kodi){
                if(progres.progresi>100){
                progres.kursi=100;//Progresi te mos kaloje 100%
            }

                printf("%s realizuar %d'%'\n",progres.nxenesi,progres.progresi);
            }
        }
       fclose(fpro);
    }
}
void progresNxenesi(){ //Shfaq te gjithe kurset dhe progresin e nje nxenesi te caktuar
    int kodi;
    printf("Shkruani username-in e nxenesit qe doni te kontrolloni:\n");
    scanf("%s",&username);
    if(gjejNxenesNeKurs(username)==0){
        printf("Nxenesi nuk gjendet i regjistruar ne asnje kurs!\n");
        return;
    }
    else{
        FILE *fpro = fopen("progres.dat","rb");
        printf("Nxenesi:%s \n Kurset qe ndjek: ",username);
        while (fread(&progres,sizeof(progres),1,fpro))
        {
            if(progres.kursi==kodi){
                if(progres.progresi>100)
                progres.kursi=100;
                printf("%d realizuar: %d'%'\n",progres.kursi,progres.progresi);
            }
        }
        fclose(fpro);
    }
}
int gjejNxenesNeKurs(char username[userMAX]){ //Kontrollon nese nje nx eshte i regjistruar ne ndonje kurs

    FILE *fpro = fopen("progres.dat","rb");
    while(fread(&progres,sizeof(progres),1,fpro)){
    if((strcmp(progres.nxenesi,username))==0){
        fclose(fpro);
        return 1;
    }
    }
        fclose(fpro);
    return 0;

}
int gjejKursiProgres(int kodi){ //kontrollon nese ekziston progres per nje kurs te caktuar
    FILE *fpro = fopen("progres.dat","rb");
    while ((fread(&progres,sizeof(progres),1,fpro)))
    {
        if((kodi==progres.kursi)){
            fclose(fpro);
            return 1;
        }
    }
    fclose(fpro);
    return 0;

}
//Autentifikon nje admin
int logInAdmin(char username[userMAX]){
    printf("\nVendos password:\n");
        scanf("%s",password);

        int booli=1;
        FILE *fa = fopen("admin.dat","rb");
        while(fread(&admin,sizeof(admin),1,fa)){
            if((strcmp(username,admin.username)==0) && (strcmp(password,admin.password)==0)){
                fclose(fa);
                booli=0;
                fclose(fa);
                return 1;
            }
        }
            if(booli==1){
            printf("\nAdmini nuk ekziston ose te dhenat jane gabim!\n");
            }
            fclose(fa);
            return 0;
}

int logInMesues(char username[userMAX]){
    printf("\nVendos password:\n");
        scanf("%s",password);

        int booli=1;
        FILE *fmesues = fopen("mesues.dat","rb");
        while(fread(&mesues,sizeof(mesues),1,fmesues)){
            if((strcmp(username,mesues.username)==0) && (strcmp(password,mesues.password)==0)){
                fclose(fmesues);
                booli=0;
             return 1;
            }
        }
            if(booli==1){
            printf("\nMesuesi nuk ekziston ose te dhenat jane gabim!\n");
            }
            return 0;
}
//Funksioni per autentifikimin e nje nxenesi
int logInNxenes(char username[userMAX]){
    printf("\nVendos password:\n");
        scanf("%s",password);

        int booli=1;
        FILE *fnxenes = fopen("nxenes.dat","rb");//Hapja e skedarit binar qe permban te dhenat e nxenesve
        while(fread(&nxenes,sizeof(nxenes),1,fnxenes)){ //Leximi i te dhenave te cdo nxenesi nga skedari
            if((strcmp(username,nxenes.username)==0) && (strcmp(password,nxenes.password)==0)){
                fclose(fnxenes);//Nese te dhenat perputhen ,mbyllet skedari dhe kthehet 1
                booli=0;
                return 1;
            }
        } // Nese nuk u gjet perdoruesi ose te dhenat jane gabim
            if(booli==1){
            printf("\nNxenesi nuk ekziston ose te dhenat jane gabim!\n");

            }
            return 0;
}




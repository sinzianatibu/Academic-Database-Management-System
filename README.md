Tibu Sinziana, 313CB

Tema 3 PCLP

Task1:

Aici ma ocup de citirea datelor despre studenti, materii si intolari dintr un fisier anume, calcularea mediilor generaleale studentilor si gestionarea memoriei alocare structurilor utilizate. PArsez fisierul (care este structurat in sectiunile STUDENTI, MATERII si INROLARI). Iau linia curenta din fisier si impart linia folosind strtok, retinand fiecare valoare in structurile pe care le am pentru fiecare atribut in parte.
Acest lucru se intampla pentru fiecare sectiune in parte, verificand inainte in care dintre ele ma aflu pentru a stii ce tip de informatii am. Tot aici, in functia citeste_secretariat, calculez media generala a fiecarui student pe baza notelor obtinute la diferite materii, rotunjita la doua zecimale.

Structura codului este urmatoarea:
round_two_decimals: Rotunjeste un numar real la doua zecimale.
calculeaza_medie_generala: Calculeaza media generala pentru fiecare student.
detele_whitespaces: Elimina spatiile albe de la inceputul si sfarsitul unui sir de caractere.
citeste_secretariat: Citeste si parseaza fisierul de date pentru a popula structura secretariat.
adauga_student: Adauga un nou student in structura secretariat.
elibereaza_secretariat: Elibereaza memoria alocata pentru structura secretariat.


Task2:
Aici implementez interogarile de tip sql (select, update si delete). Functionalitatea lor este urmatoarea:
SELECT: Selecteaza si afiseaza date specifice din tabelele studenti, materii sau inrolari pe baza unor conditii.
UPDATE: Actualizeaza valori in tabelele studenti, materii sau inrolari conform unor conditii specificate.
DELETE: Sterge inregistrari din tabelele studenti, materii sau inrolari pe baza unor conditii.

Structura codului este urmatoarea:
remove_quotes: Elimina ghilimelele dintr-un sir de caractere.
split_conditions: Imparte o clauza WHERE in conditii individuale separate prin AND.
afiseaza_studenti, afiseaza_materie, afiseaza_inrolare: Afiseaza date din tabelele studenti, materii si respectiv inrolari in functie de campurile specificate. In fiecare dintre cele 3 functii, verific ce fel de camp este si afisez pentru studentul, materia sau inrolarea respectiva informatia de care este nevoie. Daca avem *, afisez toate datele (campurile).


conditie_studenti, conditie_materie, conditie_inrolare: Evalueaza conditiile specificate pentru fiecare tabel. Aceste functii sunt esentiale pentru evaluarea conditiilor specificate in interogarile sql si determinarea daca o inregistrare din tabelul corespunzator indeplineste criteriile de selectie, actualizare sau stergere. Iau pe rand si verific fiecare caz in parte, iar cand ajung la cel de care am nevoie, returnez informatia respectiva.

Pentru urmatoarele 3 functii, am folosit exact aceeasi logica de implementare, functiile semanand foarte tare intre ele, modificand doar chestiile punctuale pentru logica fiecarei functii in parte:

executa_select: Executa interogari de tip SELECT asupra datelor. Aceasta functioneaza prin parsearea interogarii pentru a identifica campurile care trebuie selectate, tabelul tinta si conditiile de filtrare. Ulterior, itereaza prin inregistrarile tabelului specificat si, pentru fiecare inregistrare, evalueaza conditiile de filtrare utilizand functiile conditie_studenti, conditie_materie sau conditie_inrolare. Daca o inregistrare indeplineste toate conditiile, functia afiseaza campurile selectate folosind functiile afiseaza_studenti, afiseaza_materie sau afiseaza_inrolare.


executa_update: Executa interogari de tip UPDATE pentru a modifica datele existente.Functia parseaza interogarea pentru a identifica tabelul tinta, campul care trebuie actualizat si noua valoare, precum si conditiile de filtrare. Ulterior, itereaza prin inregistrarile tabelului specificat si, pentru fiecare inregistrare, evalueaza conditiile de filtrare utilizand functiile conditie_studenti, conditie_materie sau conditie_inrolare. Daca o inregistrare indeplineste toate conditiile, functia actualizeaza campul specificat cu noua valoare folosind metodele adecvate pentru fiecare tip de camp (ex: strncpy pentru siruri de caractere, conversii numerice pentru valori intregi sau reale). Verificam separat cazul pentru id, pentru ca pe acesta nu avem voie sa l modificam. Logica de implementare este identica cu cea de select, deoarece pot fi implementate foarte asemanator.


executa_delete: Executa interogari de tip DELETE pentru a elimina date din tabele.
Functia parseaza interogarea pentru a identifica tabelul tinta si conditiile de filtrare. Daca o inregistrare indeplineste toate conditiile, functia o elimina din tabelul respectiv. Pentru tabelele care contin siruri de caractere alocate dinamic (ex: materii), functia se asigura ca memoria alocata este eliberata corespunzator inainte de stergere. Logica este identica cu executa_select si executa_update, pentru ca logica de implementare este aceeasi si se pot implementa la fel.

executa_interogare: Parseaza si directioneaza interogarile catre functiile corespunzatoare (executa_select, executa_update, executa_delete). Aceasta functie identifica tipul interogarii (SELECT, UPDATE, DELETE), extrage componentele relevante (campuri, tabel, conditii) si apeleaza functia potrivita pentru a executa operatia.

main: Functia principala care incarca datele din fisierul specificat, citeste si executa interogarile, apoi elibereaza memoria alocata.


Task 3:
Am creat functiile xor_bytes, apply_s_box, apply_p_box, pad si cripteaza_studenti si am incercat sa implementez logica pentru criptarea secretariatului asa cum este descrisa in cerinta temei, bazandu ma pe pseudocodul prezentat, dar unfortunately nu functioneaza complet. Uitandu ma pe output uri, acestea au locuri in care sunt identice cu fisierele de ref, dar nu peste tot. No idea what s wrong, maybe next time it ll be better :(
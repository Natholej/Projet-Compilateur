.data
virgule: .asciiz ", "
NI: .word 0
NK: .word 0
a: .word 0
a_i: .word 0
a_j: .word 0
a_k: .word 0
iInita: .word 0
iMain: .word 0
MyFloat0: .float 0.000000

.text 

	jal Main

	Fonc_Inita:
	 li $s2, 0
	jal ArgsStart0
	end_rec0:
	 li $s2, 0
	jal Fonc_Inita_end

	ArgsStart0:

	li $s3, 4
	la $t1, NI
	lw $t0, 0($t1)
	sw $t0, a_i
	mul $s3, $s3, $t0
	la $t2, NK
	lw $t1, 0($t2)
	sw $t1, a_j
	mul $s3, $s3, $t1
	move $a0, $s3
	li $v0, 9
	syscall
	sw $v0, a

	LocStart0:

	jal DomStart0
	Op_start0:

	jal end_dom0
	DomStart0:
	li $t0, 0 #Stockage entier dans $t0

	la $t1, iInita #Stockage entier dans $t1

	sw $t0, 0($t1)
	jal StartLoop0

	IncrLoop0:
	la $t1, iInita #Stockage entier dans $t1

	lw $t0, 0($t1)
	addi $t0, $t0, 1
	sw $t0, 0($t1)
	ble $t0, 0, start_rec0

	li $t0, 0 #Stockage entier dans $t0

	la $t1, iInita #Stockage entier dans $t1

	sw $t0, 0($t1)
	jal end_rec0

	StartLoop0:

	jal start_rec0

	end_dom0:
	beq $s2, 0 end_dom_op0
	jal end_dom_incr0

	end_dom_op0:
	li $s2, 1
	jal Op_start0

	end_dom_incr0:
	jal IncrLoop0

	start_rec0:

	#PRINT INDICE
	lw $a0, iInita
	li $v0, 1
	syscall
	li $v0, 11
	li $a0, 10
	syscall
	##

	#PRINT FTAB
	#Calcul de l'offset Max
	la $t0, a_i #Charge l'adresse de i 
	lw $s4, 0($t0) #On initialise l'offsetMax à la valeur de i
	la $t0, a_j
	lw $t1, 0($t0)
	mul $s4, $s4, $t1
 #OffsetMax *= j
	#AFFICHAGE TABLEAU 
	move $t0, $s4              # Réinitialiser le nombre d'éléments (exemple: 5)
	li $t6, 0 
	lw $t4, a           # Réinitialiser le pointeur à la base du tableau
	print_loop1:
	beq $t0, $zero, done1     # Si tous les flottants sont affichés, terminer
	l.s $f0, 0($t4)          # Charger un flottant du tableau
	mov.s $f12, $f0          # Déplacer le flottant dans $f12 pour l'affichage
	li $v0, 2                # Syscall pour afficher un flottant
	syscall
	li $a0, 32
	li $v0, 11
	syscall
	addiu $t4, $t4, 4        # Passer au prochain emplacement (4 octets)
	subi $t0, $t0, 1         # Décrémenter le compteur
	addiu $t6, $t6, 1         # Incrémente le compteur
	bne $t6 20, finretour1
	li $a0, 10
	li $v0, 11
	syscall
	li $t6 0
	finretour1:
	j print_loop1
	done1:
	#Afficher un saut de ligne à la fin
	li $v0, 11 # Syscall pour afficher un caractère
	li $a0, 10 # Code ASCII pour saut de ligne
	syscall # Appeler le syscall
	##

	jal end_dom0


	Main:
	jal DomStart1
	end_rec1:
	jal exit

	LocStart1:

	jal DomStart1
	Op_start1:

	jal end_dom1
	DomStart1:
	li $t0, 0 #Stockage entier dans $t0

	la $t1, iMain #Stockage entier dans $t1

	sw $t0, 0($t1)
	jal StartLoop1

	IncrLoop1:
	la $t1, iMain #Stockage entier dans $t1

	lw $t0, 0($t1)
	addi $t0, $t0, 1
	sw $t0, 0($t1)
	ble $t0, 0, start_rec1

	li $t0, 0 #Stockage entier dans $t0

	la $t1, iMain #Stockage entier dans $t1

	sw $t0, 0($t1)
	jal end_rec1

	StartLoop1:

	jal start_rec1

	end_dom1:
	beq $s2, 0 end_dom_op1
	jal end_dom_incr1

	end_dom_op1:
	li $s2, 1
	jal Op_start1

	end_dom_incr1:
	jal IncrLoop1

	start_rec1:

	la $t0, 10
	sw $t0, NI

	li $t0, 1 # Stockage entier dans $t0
	li $t1, 2 # Stockage entier dans $t1
	add $t0, $t0, $t1 # Addition des entiers
	move $t4, $t0 # Stockage de la valeur de $t0 dans x

	move $t0, $t4
	li $t1, 2 # Stockage entier dans $t1
	add $t0, $t0, $t1 # Addition des entiers
	move $t5, $t0 # Stockage de la valeur de $t0 dans x

	move $t5, $t0 #Stockage de la valeur de $t0 dans x

	sw $t0, NK

	jal Fonc_Inita
	Fonc_Inita_end:

	jal end_dom1


	exit:
	# Fin du programme
	li $v0, 10           # Exit syscall
	syscall


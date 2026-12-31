#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

/* Masques de bits pour un registre d'etat materiel sur 8 bits */
#define REG_READY      ((uint8_t)(1u << 0)) /* Bit 0 : peripherique pret */
#define REG_TX_BUSY    ((uint8_t)(1u << 1)) /* Bit 1 : transmission en cours */
#define REG_IRQ_ENABLE ((uint8_t)(1u << 2)) /* Bit 2 : interruptions activees */
#define REG_ERROR      ((uint8_t)(1u << 7)) /* Bit 7 : erreur detectee */

static void print_register_state(uint8_t reg) {
    printf("Registre = 0x%02" PRIX8 " | READY=%d TX_BUSY=%d IRQ=%d ERROR=%d\n",
           reg,
           (reg & REG_READY) != 0,
           (reg & REG_TX_BUSY) != 0,
           (reg & REG_IRQ_ENABLE) != 0,
           (reg & REG_ERROR) != 0);
}

/*
 * Format d'un en-tete binaire compact sur 16 bits :
 * - bits 15..13 (3 bits) : version du protocole (0..7)
 * - bits 12..8  (5 bits) : type de trame (0..31)
 * - bits  7..0  (8 bits) : longueur de la charge utile en octets (0..255)
 */
static uint16_t encode_header(uint8_t version, uint8_t type, uint8_t length) {
    uint16_t v = (uint16_t)(version & 0x07u) << 13;
    uint16_t t = (uint16_t)(type & 0x1Fu) << 8;
    uint16_t l = (uint16_t)length;
    return (uint16_t)(v | t | l);
}

static void decode_header(uint16_t header,
                          uint8_t *version,
                          uint8_t *type,
                          uint8_t *length) {
    *version = (uint8_t)((header >> 13) & 0x07u);
    *type = (uint8_t)((header >> 8) & 0x1Fu);
    *length = (uint8_t)(header & 0xFFu);
}

int main(void) {
    printf("=== 1. Manipulation d'un registre d'etat (uint8_t) ===\n");
    uint8_t status_reg = 0x00u;
    print_register_state(status_reg);

    /* Activation des bits READY et IRQ_ENABLE */
    status_reg |= (uint8_t)(REG_READY | REG_IRQ_ENABLE);
    print_register_state(status_reg);

    /* Debut de transmission : activation du bit TX_BUSY */
    status_reg |= REG_TX_BUSY;
    print_register_state(status_reg);

    /* Fin de transmission : remise a zero du bit TX_BUSY */
    status_reg &= (uint8_t)(~REG_TX_BUSY);
    print_register_state(status_reg);

    /* Verification booleenne d'un drapeau */
    bool irq_active = (status_reg & REG_IRQ_ENABLE) != 0;
    printf("Interruptions actives : %s\n", irq_active ? "oui" : "non");

    printf("\n=== 2. Encodage et decodage d'un en-tete reseau (uint16_t) ===\n");
    uint16_t header = encode_header(2u, 11u, 148u);
    uint8_t version = 0;
    uint8_t type = 0;
    uint8_t length = 0;
    decode_header(header, &version, &type, &length);

    printf("En-tete brut : 0x%04" PRIX16 " (taille = %zu octets)\n",
           header, sizeof(header));
    printf("Champs decodes -> version=%" PRIu8 ", type=%" PRIu8 ", longueur=%" PRIu8 " octets\n",
           version, type, length);

    return 0;
}

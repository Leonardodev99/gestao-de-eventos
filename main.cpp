#include <gtk/gtk.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>

// ====================== CONSTANTES ======================
#define MAX_PARTICIPANTES 100
#define MAX_ATIVIDADES    20
#define TAM_NOME          100
#define TAM_EMAIL         100

// ====================== ESTRUTURA ======================
typedef struct {
    char nome[TAM_NOME];
    int idade;
    char email[TAM_EMAIL];
    char atividade[TAM_NOME];
    int presente;
} Participante;

// ====================== VARIÁVEIS GLOBAIS ======================
Participante participantes[MAX_PARTICIPANTES];
char atividades[MAX_ATIVIDADES][TAM_NOME];
int totalParticipantes = 0;
int totalAtividades = 0;

// GTK Widgets globais
GtkWidget *window;
GtkWidget *notebook;
GtkTreeStore *tree_store;
GtkWidget *tree_view;

// ====================== FUNÇÕES DE DADOS ======================
void atualizarTreeView() {
    gtk_tree_store_clear(tree_store);

    for(int i = 0; i < totalParticipantes; i++) {
        GtkTreeIter iter;
        gtk_tree_store_append(tree_store, &iter, NULL);
        gtk_tree_store_set(tree_store, &iter,
            0, i+1,
            1, participantes[i].nome,
            2, participantes[i].idade,
            3, participantes[i].email,
            4, participantes[i].atividade,
            5, participantes[i].presente ? "Sim" : "Não",
            -1);
    }
}

void mostrarMensagem(GtkWidget *parent, const char *titulo, const char *mensagem) {
    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(parent),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "%s", mensagem
    );
    gtk_window_set_title(GTK_WINDOW(dialog), titulo);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

// ====================== CALLBACKS ======================
void on_cadastrar_clicked(GtkWidget *widget, gpointer data) {
    if(totalParticipantes >= MAX_PARTICIPANTES) {
        mostrarMensagem(window, "Erro", "Limite máximo de participantes atingido!");
        return;
    }

    GtkEntry *entry_nome = GTK_ENTRY(g_object_get_data(G_OBJECT(widget), "entry_nome"));
    GtkSpinButton *spin_idade = GTK_SPIN_BUTTON(g_object_get_data(G_OBJECT(widget), "spin_idade"));
    GtkEntry *entry_email = GTK_ENTRY(g_object_get_data(G_OBJECT(widget), "entry_email"));
    GtkComboBoxText *combo_atividade = GTK_COMBO_BOX_TEXT(g_object_get_data(G_OBJECT(widget), "combo_atividade"));

    const char *nome = gtk_entry_get_text(entry_nome);
    int idade = gtk_spin_button_get_value_as_int(spin_idade);
    const char *email = gtk_entry_get_text(entry_email);
    const char *atividade = gtk_combo_box_text_get_active_text(combo_atividade);

    if(strlen(nome) == 0 || strlen(email) == 0) {
        mostrarMensagem(window, "Erro", "Preencha todos os campos!");
        return;
    }

    Participante p;
    strcpy(p.nome, nome);
    p.idade = idade;
    strcpy(p.email, email);
    strcpy(p.atividade, atividade ? atividade : "Geral");
    p.presente = 0;

    participantes[totalParticipantes] = p;
    totalParticipantes++;

    gtk_entry_set_text(entry_nome, "");
    gtk_entry_set_text(entry_email, "");
    gtk_spin_button_set_value(spin_idade, 0);

    atualizarTreeView();
    mostrarMensagem(window, "Sucesso", "Participante cadastrado com sucesso!");
}

void on_remover_clicked(GtkWidget *widget, gpointer data) {
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeIter iter;
    GtkTreeModel *model;

    if(gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int indice;
        gtk_tree_model_get(model, &iter, 0, &indice, -1);
        indice--;

        for(int i = indice; i < totalParticipantes - 1; i++) {
            participantes[i] = participantes[i+1];
        }
        totalParticipantes--;

        atualizarTreeView();
        mostrarMensagem(window, "Sucesso", "Participante removido!");
    } else {
        mostrarMensagem(window, "Erro", "Selecione um participante!");
    }
}

void on_marcar_presenca_clicked(GtkWidget *widget, gpointer data) {
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(tree_view));
    GtkTreeIter iter;
    GtkTreeModel *model;

    if(gtk_tree_selection_get_selected(selection, &model, &iter)) {
        int indice;
        gtk_tree_model_get(model, &iter, 0, &indice, -1);
        indice--;

        participantes[indice].presente = !participantes[indice].presente;
        atualizarTreeView();
    } else {
        mostrarMensagem(window, "Erro", "Selecione um participante!");
    }
}

void on_adicionar_atividade_clicked(GtkWidget *widget, gpointer data) {
    if(totalAtividades >= MAX_ATIVIDADES) {
        mostrarMensagem(window, "Erro", "Limite de atividades atingido!");
        return;
    }

    GtkEntry *entry_atividade = GTK_ENTRY(g_object_get_data(G_OBJECT(widget), "entry_atividade"));

    const char *atividade = gtk_entry_get_text(entry_atividade);

    if(strlen(atividade) == 0) {
        mostrarMensagem(window, "Erro", "Digite o nome da atividade!");
        return;
    }

    strcpy(atividades[totalAtividades], atividade);
    totalAtividades++;

    gtk_entry_set_text(entry_atividade, "");
    mostrarMensagem(window, "Sucesso", "Atividade adicionada!");
}

void on_estatisticas_clicked(GtkWidget *widget, gpointer data) {
    if(totalParticipantes == 0) {
        mostrarMensagem(window, "Estatísticas", "Nenhum participante cadastrado!");
        return;
    }

    int presentes = 0;
    for(int i = 0; i < totalParticipantes; i++) {
        if(participantes[i].presente) presentes++;
    }

    char buffer[1000];
    sprintf(buffer, "Total de Participantes: %d\nTotal de Presentes: %d\n\nPor Atividade:\n",
            totalParticipantes, presentes);

    for(int j = 0; j < totalAtividades; j++) {
        int cont = 0;
        for(int i = 0; i < totalParticipantes; i++) {
            if(strcmp(participantes[i].atividade, atividades[j]) == 0) {
                cont++;
            }
        }
        sprintf(buffer + strlen(buffer), "%s: %d\n", atividades[j], cont);
    }

    mostrarMensagem(window, "Estatísticas do Evento", buffer);
}

void on_window_destroy(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

// ====================== FUNÇÃO PRINCIPAL ======================
int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    // Criar janela principal
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Sistema de Gestão de Eventos");
    gtk_window_set_default_size(GTK_WINDOW(window), 900, 600);
    g_signal_connect(window, "destroy", G_CALLBACK(on_window_destroy), NULL);

    // Container principal
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_add(GTK_CONTAINER(window), main_box);
    gtk_container_set_border_width(GTK_CONTAINER(main_box), 10);

    // Notebook (abas)
    notebook = gtk_notebook_new();
    gtk_box_pack_start(GTK_BOX(main_box), notebook, TRUE, TRUE, 0);

    // ====================== ABA 1: CADASTRO ======================
    GtkWidget *vbox_cadastro = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox_cadastro), 10);

    GtkWidget *label_nome = gtk_label_new("Nome:");
    GtkWidget *entry_nome = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_nome), "Digite o nome");

    GtkWidget *label_idade = gtk_label_new("Idade:");
    GtkWidget *spin_idade = gtk_spin_button_new_with_range(0, 150, 1);

    GtkWidget *label_email = gtk_label_new("Email:");
    GtkWidget *entry_email = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_email), "Digite o email");

    GtkWidget *label_atividade = gtk_label_new("Atividade:");
    GtkWidget *combo_atividade = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo_atividade), "Geral");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_atividade), 0);

    GtkWidget *button_cadastrar = gtk_button_new_with_label("Cadastrar");

    gtk_box_pack_start(GTK_BOX(vbox_cadastro), label_nome, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), entry_nome, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), label_idade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), spin_idade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), label_email, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), entry_email, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), label_atividade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), combo_atividade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_cadastro), button_cadastrar, FALSE, FALSE, 0);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox_cadastro, gtk_label_new("Cadastro"));

    // ====================== ABA 2: PARTICIPANTES ======================
    GtkWidget *vbox_participantes = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox_participantes), 10);

    // TreeView
    tree_store = gtk_tree_store_new(6,
        G_TYPE_INT,      // ID
        G_TYPE_STRING,   // Nome
        G_TYPE_INT,      // Idade
        G_TYPE_STRING,   // Email
        G_TYPE_STRING,   // Atividade
        G_TYPE_STRING    // Presente
    );

    tree_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(tree_store));

    // Colunas
    GtkCellRenderer *renderer = gtk_cell_renderer_text_new();
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "ID", renderer, "text", 0, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "Nome", renderer, "text", 1, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "Idade", renderer, "text", 2, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "Email", renderer, "text", 3, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "Atividade", renderer, "text", 4, NULL);
    gtk_tree_view_insert_column_with_attributes(GTK_TREE_VIEW(tree_view), -1, "Presente", renderer, "text", 5, NULL);

    GtkWidget *scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_container_add(GTK_CONTAINER(scroll), tree_view);

    GtkWidget *hbox_botoes = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    GtkWidget *button_remover = gtk_button_new_with_label("Remover");
    GtkWidget *button_presenca = gtk_button_new_with_label("Marcar Presença");

    gtk_box_pack_start(GTK_BOX(hbox_botoes), button_remover, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(hbox_botoes), button_presenca, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(vbox_participantes), scroll, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_participantes), hbox_botoes, FALSE, FALSE, 0);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox_participantes, gtk_label_new("Participantes"));

    // ====================== ABA 3: ATIVIDADES ======================
    GtkWidget *vbox_atividades = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox_atividades), 10);

    GtkWidget *label_nova_atividade = gtk_label_new("Nova Atividade:");
    GtkWidget *entry_atividade = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_atividade), "Digite o nome da atividade");

    GtkWidget *button_adicionar_atividade = gtk_button_new_with_label("Adicionar");

    gtk_box_pack_start(GTK_BOX(vbox_atividades), label_nova_atividade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_atividades), entry_atividade, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox_atividades), button_adicionar_atividade, FALSE, FALSE, 0);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox_atividades, gtk_label_new("Atividades"));

    // ====================== ABA 4: ESTATÍSTICAS ======================
    GtkWidget *vbox_stats = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(vbox_stats), 10);

    GtkWidget *button_estatisticas = gtk_button_new_with_label("Ver Estatísticas");

    gtk_box_pack_start(GTK_BOX(vbox_stats), button_estatisticas, FALSE, FALSE, 0);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox_stats, gtk_label_new("Estatísticas"));

    // ====================== CALLBACKS ======================
    g_object_set_data(G_OBJECT(button_cadastrar), "entry_nome", entry_nome);
    g_object_set_data(G_OBJECT(button_cadastrar), "spin_idade", spin_idade);
    g_object_set_data(G_OBJECT(button_cadastrar), "entry_email", entry_email);
    g_object_set_data(G_OBJECT(button_cadastrar), "combo_atividade", combo_atividade);

    g_object_set_data(G_OBJECT(button_adicionar_atividade), "entry_atividade", entry_atividade);

    g_signal_connect(button_cadastrar, "clicked", G_CALLBACK(on_cadastrar_clicked), NULL);
    g_signal_connect(button_remover, "clicked", G_CALLBACK(on_remover_clicked), NULL);
    g_signal_connect(button_presenca, "clicked", G_CALLBACK(on_marcar_presenca_clicked), NULL);
    g_signal_connect(button_adicionar_atividade, "clicked", G_CALLBACK(on_adicionar_atividade_clicked), NULL);
    g_signal_connect(button_estatisticas, "clicked", G_CALLBACK(on_estatisticas_clicked), NULL);

    // Mostrar tudo
    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}

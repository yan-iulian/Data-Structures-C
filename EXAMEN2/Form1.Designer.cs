namespace EXAMEN2
{
    partial class FormPrincipal
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.ProduseGridView = new System.Windows.Forms.DataGridView();
            this.statusStrip1 = new System.Windows.Forms.StatusStrip();
            this.toolStripStatusLabelNumarProduse = new System.Windows.Forms.ToolStripStatusLabel();
            this.toolStripStatusLabelValoareTotala = new System.Windows.Forms.ToolStripStatusLabel();
            this.adaugaButton = new System.Windows.Forms.Button();
            ((System.ComponentModel.ISupportInitialize)(this.ProduseGridView)).BeginInit();
            this.statusStrip1.SuspendLayout();
            this.SuspendLayout();
            // 
            // ProduseGridView
            // 
            this.ProduseGridView.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.ProduseGridView.Location = new System.Drawing.Point(32, 52);
            this.ProduseGridView.Name = "ProduseGridView";
            this.ProduseGridView.RowHeadersWidth = 51;
            this.ProduseGridView.RowTemplate.Height = 24;
            this.ProduseGridView.Size = new System.Drawing.Size(717, 374);
            this.ProduseGridView.TabIndex = 0;
            this.ProduseGridView.CellContentClick += new System.Windows.Forms.DataGridViewCellEventHandler(this.ProduseGridView_CellContentClick);
            this.ProduseGridView.KeyDown += new System.Windows.Forms.KeyEventHandler(this.ProduseGridView_KeyDown);
            // 
            // statusStrip1
            // 
            this.statusStrip1.ImageScalingSize = new System.Drawing.Size(20, 20);
            this.statusStrip1.Items.AddRange(new System.Windows.Forms.ToolStripItem[] {
            this.toolStripStatusLabelNumarProduse,
            this.toolStripStatusLabelValoareTotala});
            this.statusStrip1.Location = new System.Drawing.Point(0, 620);
            this.statusStrip1.Name = "statusStrip1";
            this.statusStrip1.Size = new System.Drawing.Size(1467, 26);
            this.statusStrip1.TabIndex = 1;
            this.statusStrip1.Text = "statusStrip1";
            this.statusStrip1.ItemClicked += new System.Windows.Forms.ToolStripItemClickedEventHandler(this.statusStrip1_ItemClicked);
            // 
            // toolStripStatusLabelNumarProduse
            // 
            this.toolStripStatusLabelNumarProduse.Name = "toolStripStatusLabelNumarProduse";
            this.toolStripStatusLabelNumarProduse.Size = new System.Drawing.Size(83, 20);
            this.toolStripStatusLabelNumarProduse.Text = "Nr produse";
            // 
            // toolStripStatusLabelValoareTotala
            // 
            this.toolStripStatusLabelValoareTotala.Name = "toolStripStatusLabelValoareTotala";
            this.toolStripStatusLabelValoareTotala.Size = new System.Drawing.Size(104, 20);
            this.toolStripStatusLabelValoareTotala.Text = "Valoare Totala";
            // 
            // adaugaButton
            // 
            this.adaugaButton.Location = new System.Drawing.Point(880, 63);
            this.adaugaButton.Name = "adaugaButton";
            this.adaugaButton.Size = new System.Drawing.Size(154, 97);
            this.adaugaButton.TabIndex = 2;
            this.adaugaButton.Text = "Adauga un nou produs";
            this.adaugaButton.UseVisualStyleBackColor = true;
            this.adaugaButton.Click += new System.EventHandler(this.adaugaButton_Click);
            // 
            // FormPrincipal
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1467, 646);
            this.Controls.Add(this.adaugaButton);
            this.Controls.Add(this.statusStrip1);
            this.Controls.Add(this.ProduseGridView);
            this.Name = "FormPrincipal";
            this.Text = "Form Principal";
            ((System.ComponentModel.ISupportInitialize)(this.ProduseGridView)).EndInit();
            this.statusStrip1.ResumeLayout(false);
            this.statusStrip1.PerformLayout();
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.DataGridView ProduseGridView;
        private System.Windows.Forms.StatusStrip statusStrip1;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabelNumarProduse;
        private System.Windows.Forms.ToolStripStatusLabel toolStripStatusLabelValoareTotala;
        private System.Windows.Forms.Button adaugaButton;
    }
}


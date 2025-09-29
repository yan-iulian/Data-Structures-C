namespace seminar5
{
    partial class Form1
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
            this.btnAduna = new System.Windows.Forms.Button();
            this.Nr1 = new System.Windows.Forms.TextBox();
            this.nr2 = new System.Windows.Forms.TextBox();
            this.labelRezultat = new System.Windows.Forms.Label();
            this.SuspendLayout();
            // 
            // btnAduna
            // 
            this.btnAduna.Location = new System.Drawing.Point(732, 275);
            this.btnAduna.Name = "btnAduna";
            this.btnAduna.Size = new System.Drawing.Size(162, 66);
            this.btnAduna.TabIndex = 0;
            this.btnAduna.Text = "Aduna";
            this.btnAduna.UseVisualStyleBackColor = true;
            this.btnAduna.Click += new System.EventHandler(this.btnAduna_Click);
            // 
            // Nr1
            // 
            this.Nr1.Location = new System.Drawing.Point(37, 87);
            this.Nr1.Name = "Nr1";
            this.Nr1.Size = new System.Drawing.Size(191, 22);
            this.Nr1.TabIndex = 1;
            this.Nr1.TextChanged += new System.EventHandler(this.Nr1_TextChanged);
            // 
            // nr2
            // 
            this.nr2.Location = new System.Drawing.Point(574, 87);
            this.nr2.Name = "nr2";
            this.nr2.Size = new System.Drawing.Size(210, 22);
            this.nr2.TabIndex = 2;
            // 
            // labelRezultat
            // 
            this.labelRezultat.AutoSize = true;
            this.labelRezultat.Location = new System.Drawing.Point(370, 194);
            this.labelRezultat.Name = "labelRezultat";
            this.labelRezultat.Size = new System.Drawing.Size(49, 16);
            this.labelRezultat.TabIndex = 3;
            this.labelRezultat.Text = "rezultat";
            this.labelRezultat.Click += new System.EventHandler(this.label1_Click);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(988, 393);
            this.Controls.Add(this.labelRezultat);
            this.Controls.Add(this.nr2);
            this.Controls.Add(this.Nr1);
            this.Controls.Add(this.btnAduna);
            this.Name = "Form1";
            this.Text = "Form1";
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        private System.Windows.Forms.Button btnAduna;
        private System.Windows.Forms.TextBox Nr1;
        private System.Windows.Forms.TextBox nr2;
        private System.Windows.Forms.Label labelRezultat;
    }
}


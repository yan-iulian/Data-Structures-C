namespace EXAMEN1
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
            this.cosDeCumparaturiGridView = new System.Windows.Forms.DataGridView();
            ((System.ComponentModel.ISupportInitialize)(this.cosDeCumparaturiGridView)).BeginInit();
            this.SuspendLayout();
            // 
            // cosDeCumparaturiGridView
            // 
            this.cosDeCumparaturiGridView.AllowUserToAddRows = false;
            this.cosDeCumparaturiGridView.AllowUserToDeleteRows = false;
            this.cosDeCumparaturiGridView.ColumnHeadersHeightSizeMode = System.Windows.Forms.DataGridViewColumnHeadersHeightSizeMode.AutoSize;
            this.cosDeCumparaturiGridView.Location = new System.Drawing.Point(77, 85);
            this.cosDeCumparaturiGridView.Name = "cosDeCumparaturiGridView";
            this.cosDeCumparaturiGridView.ReadOnly = true;
            this.cosDeCumparaturiGridView.RowHeadersWidth = 51;
            this.cosDeCumparaturiGridView.RowTemplate.Height = 24;
            this.cosDeCumparaturiGridView.Size = new System.Drawing.Size(864, 427);
            this.cosDeCumparaturiGridView.TabIndex = 0;
            this.cosDeCumparaturiGridView.CellContentClick += new System.Windows.Forms.DataGridViewCellEventHandler(this.dataGridView1_CellContentClick);
            // 
            // Form1
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(8F, 16F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(1119, 579);
            this.Controls.Add(this.cosDeCumparaturiGridView);
            this.Name = "Form1";
            this.Text = "Form1";
            ((System.ComponentModel.ISupportInitialize)(this.cosDeCumparaturiGridView)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.DataGridView cosDeCumparaturiGridView;
    }
}


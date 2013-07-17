<Global.Microsoft.VisualBasic.CompilerServices.DesignerGenerated()> _
Partial Class Form1
    Inherits System.Windows.Forms.Form

    'Form은 Dispose를 재정의하여 구성 요소 목록을 정리합니다.
    <System.Diagnostics.DebuggerNonUserCode()> _
    Protected Overrides Sub Dispose(ByVal disposing As Boolean)
        Try
            If disposing AndAlso components IsNot Nothing Then
                components.Dispose()
            End If
        Finally
            MyBase.Dispose(disposing)
        End Try
    End Sub

    'Windows Form 디자이너에 필요합니다.
    Private components As System.ComponentModel.IContainer

    '참고: 다음 프로시저는 Windows Form 디자이너에 필요합니다.
    '수정하려면 Windows Form 디자이너를 사용하십시오.  
    '코드 편집기를 사용하여 수정하지 마십시오.
    <System.Diagnostics.DebuggerStepThrough()> _
    Private Sub InitializeComponent()
        Me.TextBox_Result = New System.Windows.Forms.TextBox
        Me.Combo_ModeType = New System.Windows.Forms.ComboBox
        Me.Label1 = New System.Windows.Forms.Label
        Me.Label2 = New System.Windows.Forms.Label
        Me.Combo_ReadType = New System.Windows.Forms.ComboBox
        Me.ModeStart = New System.Windows.Forms.Button
        Me.ModeStop = New System.Windows.Forms.Button
        Me.Button1 = New System.Windows.Forms.Button
        Me.SuspendLayout()
        '
        'TextBox_Result
        '
        Me.TextBox_Result.BorderStyle = System.Windows.Forms.BorderStyle.FixedSingle
        Me.TextBox_Result.Font = New System.Drawing.Font("굴림", 9.75!, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, CType(129, Byte))
        Me.TextBox_Result.Location = New System.Drawing.Point(0, 98)
        Me.TextBox_Result.Multiline = True
        Me.TextBox_Result.Name = "TextBox_Result"
        Me.TextBox_Result.ScrollBars = System.Windows.Forms.ScrollBars.Vertical
        Me.TextBox_Result.Size = New System.Drawing.Size(739, 300)
        Me.TextBox_Result.TabIndex = 1
        '
        'Combo_ModeType
        '
        Me.Combo_ModeType.FormattingEnabled = True
        Me.Combo_ModeType.Location = New System.Drawing.Point(89, 9)
        Me.Combo_ModeType.Name = "Combo_ModeType"
        Me.Combo_ModeType.Size = New System.Drawing.Size(131, 20)
        Me.Combo_ModeType.TabIndex = 3
        '
        'Label1
        '
        Me.Label1.AutoSize = True
        Me.Label1.Location = New System.Drawing.Point(4, 9)
        Me.Label1.Name = "Label1"
        Me.Label1.Size = New System.Drawing.Size(70, 12)
        Me.Label1.TabIndex = 4
        Me.Label1.Text = "Mode Type"
        '
        'Label2
        '
        Me.Label2.AutoSize = True
        Me.Label2.Location = New System.Drawing.Point(243, 17)
        Me.Label2.Name = "Label2"
        Me.Label2.Size = New System.Drawing.Size(106, 12)
        Me.Label2.TabIndex = 5
        Me.Label2.Text = "Reader start Type"
        '
        'Combo_ReadType
        '
        Me.Combo_ReadType.FormattingEnabled = True
        Me.Combo_ReadType.Location = New System.Drawing.Point(373, 12)
        Me.Combo_ReadType.Name = "Combo_ReadType"
        Me.Combo_ReadType.Size = New System.Drawing.Size(121, 20)
        Me.Combo_ReadType.TabIndex = 6
        '
        'ModeStart
        '
        Me.ModeStart.Location = New System.Drawing.Point(6, 42)
        Me.ModeStart.Name = "ModeStart"
        Me.ModeStart.Size = New System.Drawing.Size(82, 33)
        Me.ModeStart.TabIndex = 7
        Me.ModeStart.Text = "Mode Start"
        Me.ModeStart.UseVisualStyleBackColor = True
        '
        'ModeStop
        '
        Me.ModeStop.Location = New System.Drawing.Point(105, 42)
        Me.ModeStop.Name = "ModeStop"
        Me.ModeStop.Size = New System.Drawing.Size(83, 33)
        Me.ModeStop.TabIndex = 8
        Me.ModeStop.Text = "Mode Stop"
        Me.ModeStop.UseVisualStyleBackColor = True
        '
        'Button1
        '
        Me.Button1.Location = New System.Drawing.Point(222, 42)
        Me.Button1.Name = "Button1"
        Me.Button1.Size = New System.Drawing.Size(95, 33)
        Me.Button1.TabIndex = 9
        Me.Button1.Text = "Data Write"
        Me.Button1.UseVisualStyleBackColor = True
        '
        'Form1
        '
        Me.AutoScaleDimensions = New System.Drawing.SizeF(7.0!, 12.0!)
        Me.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font
        Me.ClientSize = New System.Drawing.Size(770, 448)
        Me.Controls.Add(Me.Button1)
        Me.Controls.Add(Me.ModeStop)
        Me.Controls.Add(Me.ModeStart)
        Me.Controls.Add(Me.Combo_ReadType)
        Me.Controls.Add(Me.Label2)
        Me.Controls.Add(Me.Label1)
        Me.Controls.Add(Me.Combo_ModeType)
        Me.Controls.Add(Me.TextBox_Result)
        Me.Name = "Form1"
        Me.Text = "Form1"
        Me.ResumeLayout(False)
        Me.PerformLayout()

    End Sub
    Friend WithEvents TextBox_Result As System.Windows.Forms.TextBox
    Friend WithEvents Combo_ModeType As System.Windows.Forms.ComboBox
    Friend WithEvents Label1 As System.Windows.Forms.Label
    Friend WithEvents Label2 As System.Windows.Forms.Label
    Friend WithEvents Combo_ReadType As System.Windows.Forms.ComboBox
    Friend WithEvents ModeStart As System.Windows.Forms.Button
    Friend WithEvents ModeStop As System.Windows.Forms.Button
    Friend WithEvents Button1 As System.Windows.Forms.Button

End Class

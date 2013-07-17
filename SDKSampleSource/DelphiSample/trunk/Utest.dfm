object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 304
  ClientWidth = 643
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnCreate = FormCreate
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 8
    Top = 8
    Width = 53
    Height = 13
    Caption = 'Mode Type'
  end
  object Label2: TLabel
    Left = 288
    Top = 8
    Width = 83
    Height = 13
    Caption = 'Reader start kind'
  end
  object Button1: TButton
    Left = 8
    Top = 35
    Width = 137
    Height = 38
    Caption = 'Mode Start'
    TabOrder = 0
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 176
    Top = 35
    Width = 145
    Height = 38
    Caption = 'Mode Stop'
    TabOrder = 1
    OnClick = Button2Click
  end
  object ComboBox1: TComboBox
    Left = 88
    Top = 8
    Width = 145
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 2
    Text = 'ComboBox1'
  end
  object ComboBox2: TComboBox
    Left = 408
    Top = 8
    Width = 145
    Height = 21
    ImeName = 'Microsoft IME 2010'
    TabOrder = 3
    Text = 'ComboBox2'
  end
  object ListBox1: TListBox
    Left = 8
    Top = 96
    Width = 627
    Height = 185
    ImeName = 'Microsoft IME 2010'
    ItemHeight = 13
    TabOrder = 4
  end
  object Button3: TButton
    Left = 368
    Top = 35
    Width = 153
    Height = 38
    Caption = 'Data Write'
    TabOrder = 5
    OnClick = Button3Click
  end
end

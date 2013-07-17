Public Class Form1
    Public explicit
    Dim sned(1026) As Byte
    Dim resp(1026) As Byte
    Dim point As UInteger
    Dim nfcopenok As Boolean
    Function funcReader(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventReaderKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger
        Dim msg As String
        msg = "=>Reader"

        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Function
    Function funcP2p(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventP2PKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger
        Dim msg As String
        msg = "=>P2p"

        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Function
    Function funcCard(ByRef lpThreadParameter As Integer, ByVal readkind As AQEventCardKind, ByVal eventdata As Byte, ByVal eventdatalen As Integer) As UInteger
        Dim msg As String
        msg = "=>Card"

        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Function
    Private Sub ModeStart_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles ModeStart.Click
        Dim msg As String
        Dim ReaderType As AQPollingReaderType
        msg = "=>"
        Select Case Combo_ModeType.SelectedIndex
            Case 0
                If SetNFCCardMode(AddressOf funcCard) = AQErrorCode.Any_Ok Then
                    msg = msg & vbCrLf & "Card Mode Ok"
                End If
            Case 1
                If SetNFCP2PMode(AddressOf funcP2p) = AQErrorCode.Any_Ok Then
                    msg = msg & vbCrLf & "Card Mode Ok"
                End If
            Case 2
                Select Case Combo_ReadType.SelectedIndex
                    Case 0
                        ReaderType = AQPollingReaderType.Reader_TypeA
                    Case 1
                        ReaderType = AQPollingReaderType.Reader_TypeB
                    Case 2
                        ReaderType = AQPollingReaderType.Reader_Felica212
                    Case 3
                        ReaderType = AQPollingReaderType.Reader_Felica424
                    Case 4
                        ReaderType = AQPollingReaderType.Reader_Iso15693
                End Select
                If SetNFCReaderMode(AddressOf funcReader, ReaderType) = AQErrorCode.Any_Ok Then
                    msg = msg & vbCrLf & "Card Mode Ok"
                End If
        End Select
        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Sub
    Private Sub ModeStop_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles ModeStop.Click
        PollingStop()
    End Sub
    Private Sub Form1_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

        Dim msg As String
        Dim ErrorCode As AQErrorCode
        msg = "=>"
        Combo_ModeType.Items.Clear()
        Combo_ModeType.Items.Add("Card Mode")
        Combo_ModeType.Items.Add("P2P Mode")
        Combo_ModeType.Items.Add("Reader Mode")
        Combo_ModeType.SelectedIndex = 0

        Combo_ReadType.Items.Clear()
        Combo_ReadType.Items.Add("Reader_None")
        Combo_ReadType.Items.Add("Reader_TypeA")
        Combo_ReadType.Items.Add("Reader_Felica212")
        Combo_ReadType.Items.Add("Reader_Felica424")
        Combo_ReadType.Items.Add("Reader_Iso15693")
        Combo_ReadType.SelectedIndex = 0

        'msg = CStr(ret) //숫자 스트링으로
        msg = "codeexport : " & msg
        'msg = msg & vbCrLf & "messge add"
        ErrorCode = AQNFCManager(0)
        Select Case ErrorCode
            Case AQErrorCode.Any_Ok
                msg = msg & vbCrLf & "NFC Ok"
                nfcopenok = True
            Case AQErrorCode.Any_E_NotNfcOpen
                msg = msg & vbCrLf & "Not Open"
            Case AQErrorCode.Any_E_NotSerialPort
                msg = msg & vbCrLf & "NotSerialPort"
        End Select
        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Sub
    Private Sub Form1_FormClosed(ByVal sender As System.Object, ByVal e As System.Windows.Forms.FormClosedEventArgs) Handles MyBase.FormClosed
        AQNFCDestroy()
    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button1.Click
        Dim ErrorCode As AQErrorCode
        Dim msg As String
        Dim googleuri As String
        Dim result() As Byte
        Dim encoding As New System.Text.ASCIIEncoding()
        googleuri = "http://www.imyq.co.kr"

        result = encoding.GetBytes(googleuri)


        ErrorCode = ActiveUriDataWrite(NfcHeader.header_full, result(0), googleuri.Length)
        msg = "=>"
        If ErrorCode = AQErrorCode.Any_Ok Then
            msg = msg & vbCrLf & "write ok"
        Else
            msg = msg & vbCrLf & "write faile"
        End If
        TextBox_Result.Text = TextBox_Result.Text & vbCrLf & Trim(msg)
    End Sub
End Class

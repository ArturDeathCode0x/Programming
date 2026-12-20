import java.util.Scanner;

public class codicaocase{
    public static void main(String[] args){
        Scanner scanner = new Scanner (System.in);
        System.out.println("Digite um numero 0 a 7:");
        int dia = scanner.nextInt();
      switch (dia) {
        case 1:
            System.out.println("Domingo");
            break;
      
        case 2:
            System.out.println("segunda-feira");
            break;
        
        case 3:
            System.out.println("terca-feira");
            break;
        case 4:
            System.out.println("quarta-feira");
            break;
        case 5:
            System.out.println("quintal-feira");        
            break;
        case 6:
            System.out.println("sexta-feira");
        case 7:
            System.out.println("sabado");        
            break;
        default:
            System.out.println("numero invalidado .por farvo ,insira um numero entre 1 e 7.");

        
        }
    }
    
}

public class condicaobolean {
    public static void main(String[] args){
    
        int idade = 20;
        boolean loginAtivo = true;


        if(idade >= 18 && loginAtivo){
             System.out.println("usuario logado");
        }
        else{
            System.out.println("usuario nao logado");
        }

    }
}